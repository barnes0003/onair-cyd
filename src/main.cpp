#include <Arduino.h>
#include <WiFi.h>
#include <time.h>

#include <algorithm>

#include "display.h"
#include "format.h"
#include "hold_detector.h"
#include "led.h"
#include "settings.h"
#include "status_tracker.h"
#include "touch.h"
#include "twitch_client.h"
#include "wifi_setup.h"

namespace {

constexpr uint32_t POLL_MS = 30000;
// Refresh the token an hour before Twitch says it expires, and at least once a day
// (also keeps the age math well clear of the ~49-day millis() wrap).
constexpr uint32_t TOKEN_MARGIN_S = 3600;
constexpr uint32_t TOKEN_MAX_AGE_S = 24 * 3600;
// Any real clock is past this (Nov 2023); before NTP syncs, time() is near 1970.
constexpr time_t CLOCK_SYNCED_AFTER = 1700000000;

Settings settings;
HoldDetector hold(5000);
StatusTracker tracker;

std::string token;
uint32_t tokenGotMs = 0;
uint32_t tokenLifeS = 0;

uint32_t lastPollMs = 0;
bool polledOnce = false;
bool shownLive = false;

bool tokenFresh(uint32_t now) {
  if (token.empty()) return false;
  return (now - tokenGotMs) / 1000 < tokenLifeS;
}

bool refreshToken(uint32_t now) {
  token.clear();
  TokenInfo t;
  if (!twitchFetchToken(settings, t)) return false;
  token = t.accessToken;
  tokenGotMs = now;
  const uint32_t usable = t.expiresIn > TOKEN_MARGIN_S ? t.expiresIn - TOKEN_MARGIN_S : t.expiresIn / 2;
  tokenLifeS = std::min(usable, TOKEN_MAX_AGE_S);
  return true;
}

void poll(uint32_t now) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi down - reconnecting.");
    WiFi.reconnect();
    tracker.onFailure(now);
    return;
  }
  if (!tokenFresh(now) && !refreshToken(now)) {
    tracker.onFailure(now);
    return;
  }

  StreamInfo info;
  int code = twitchFetchStream(settings, token, info);
  if (code == 401) {  // token expired or revoked: get a new one and retry once
    Serial.println("Twitch 401 - refreshing token.");
    code = refreshToken(now) ? twitchFetchStream(settings, token, info) : code;
  }

  if (code == 200) {
    tracker.onSuccess(info, now);
    Serial.printf("%s is %s\n", settings.username.c_str(), info.live ? "LIVE" : "offline");
  } else {
    Serial.printf("Twitch check failed: %d\n", code);
    tracker.onFailure(now);
  }
}

void redraw(bool force) {
  const bool live = tracker.live();
  if (force || live != shownLive) {
    displayShowState(live);
    ledSetLive(live);
    shownLive = live;
  }

  if (live) {
    const StreamInfo& info = tracker.info();
    const time_t now = time(nullptr);
    const int64_t up = (info.startedAt < 0 || now < CLOCK_SYNCED_AFTER) ? -1 : int64_t(now) - info.startedAt;
    displayShowStats(formatUptime(up), formatViewers(info.viewers));
  } else {
    displayShowStats("---", "---");
  }
  displayShowWarning(tracker.warning());
}

}  // namespace

void setup() {
  Serial.begin(115200);

  ledBegin();
  ledSetLive(true);  // LED check: green for 2 s at boot
  displayBegin();
  displayShowState(false);
  displayShowStats("---", "---");
  touchBegin();
  delay(2000);
  ledSetLive(false);

  const bool complete = settingsLoad(settings);
  if (!wifiConnectOrSetup(settings, !complete)) {
    Serial.println("Setup incomplete or Wi-Fi failed - restarting.");
    delay(2000);
    ESP.restart();
  }
  WiFi.setAutoReconnect(true);

  Serial.printf("Connected to %s, IP %s, Twitch user '%s'\n", WiFi.SSID().c_str(),
                WiFi.localIP().toString().c_str(), settings.username.c_str());

  configTime(0, 0, "pool.ntp.org", "time.nist.gov");  // UTC; needed for uptime
  redraw(true);  // the portal may have drawn the setup screen
}

void loop() {
  const uint32_t now = millis();

  if (hold.update(touchPressed(), now)) {
    Serial.println("5 s hold - opening setup portal.");
    wifiConnectOrSetup(settings, true);
    ESP.restart();
  }

  if (!polledOnce || now - lastPollMs >= POLL_MS) {
    polledOnce = true;
    lastPollMs = now;
    poll(now);
    redraw(false);
  }

  delay(20);
}
