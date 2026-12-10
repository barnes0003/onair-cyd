#include "wifi_setup.h"

#include <WiFi.h>
#include <WiFiManager.h>

#include <algorithm>
#include <cctype>
#include <vector>

#include "display.h"

namespace {

constexpr const char* AP_NAME = "OnAirCYD-Setup";
bool paramsSubmitted = false;

// Phones like to add a trailing space after autocomplete.
std::string trim(const char* in) {
  std::string s = in ? in : "";
  auto notSpace = [](unsigned char c) { return !std::isspace(c); };
  s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
  s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
  return s;
}

}  // namespace

bool wifiConnectOrSetup(Settings& s, bool forcePortal) {
  WiFi.mode(WIFI_STA);
  WiFiManager wm;
  wm.setDebugOutput(false);  // its debug log can echo form fields, including the Client Secret
  paramsSubmitted = false;

  WiFiManagerParameter pUser("user", "Twitch username", s.username.c_str(), 40);
  WiFiManagerParameter pCid("cid", "Twitch Client ID", s.clientId.c_str(), 64);
  // The saved secret is never sent back to the browser. Blank = keep the saved one.
  WiFiManagerParameter pSec("csec",
                            s.clientSecret.empty() ? "Twitch Client Secret"
                                                   : "Twitch Client Secret (leave blank to keep saved)",
                            "", 64, "type='password'");
  wm.addParameter(&pUser);
  wm.addParameter(&pCid);
  wm.addParameter(&pSec);

  std::vector<const char*> menu = {"wifi", "info", "exit"};  // no firmware "Update" page
  wm.setMenu(menu);
  wm.setTitle("OnAirCYD");
  // First setup / 5 s hold: stay open until done. Saved Wi-Fi that won't connect (router down):
  // give up after 3 min so main.cpp restarts and tries the saved Wi-Fi again.
  wm.setConfigPortalTimeout(forcePortal ? 0 : 180);
  wm.setBreakAfterConfig(true);   // return (and save Twitch fields) even if Wi-Fi fails
  wm.setAPCallback([](WiFiManager*) { displayShowSetup(); });
  wm.setSaveParamsCallback([]() { paramsSubmitted = true; });

  const bool connected = forcePortal ? wm.startConfigPortal(AP_NAME) : wm.autoConnect(AP_NAME);

  if (paramsSubmitted) {
    Settings n = s;
    std::string user = trim(pUser.getValue());
    std::transform(user.begin(), user.end(), user.begin(),
                   [](unsigned char c) { return std::tolower(c); });  // Twitch logins are lowercase
    if (!user.empty()) n.username = user;
    n.clientId = trim(pCid.getValue());
    std::string sec = trim(pSec.getValue());
    if (!sec.empty()) n.clientSecret = sec;
    settingsSave(n);
    s = n;
    Serial.println("Settings saved.");  // never print the values
  }

  return connected && !s.clientId.empty() && !s.clientSecret.empty();
}
