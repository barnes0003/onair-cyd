#pragma once
#include <string>

// Twitch settings entered in the setup portal. Stored in ESP32 Preferences (namespace "onair"),
// never in source code.
struct Settings {
  std::string username, clientId, clientSecret;
};

// Fills s. Username defaults to "bbreadman". Returns false if Client ID or Secret is missing.
bool settingsLoad(Settings& s);
void settingsSave(const Settings& s);
