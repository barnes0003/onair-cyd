#include <Arduino.h>
#include <WiFi.h>

#include "display.h"
#include "hold_detector.h"
#include "led.h"
#include "settings.h"
#include "touch.h"
#include "wifi_setup.h"

// Task 5: boot, Wi-Fi/setup portal, saved settings, LED and 5 s touch hold.
// The Twitch polling loop is added in Task 6.

namespace {
Settings settings;
HoldDetector hold(5000);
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

  Serial.printf("Connected to %s, IP %s, Twitch user '%s'\n", WiFi.SSID().c_str(),
                WiFi.localIP().toString().c_str(), settings.username.c_str());
  displayShowState(false);  // the portal may have drawn the setup screen
  displayShowStats("---", "---");
}

void loop() {
  if (hold.update(touchPressed(), millis())) {
    Serial.println("5 s hold - opening setup portal.");
    wifiConnectOrSetup(settings, true);
    ESP.restart();
  }
  delay(20);
}
