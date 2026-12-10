#pragma once
#include "settings.h"

// Joins saved Wi-Fi, or opens the "OnAirCYD-Setup" portal (shows the setup screen while open).
// forcePortal = true always opens the portal (first boot / 5 s hold) with no time limit.
// Otherwise, if saved Wi-Fi fails, the portal closes after 3 minutes and this returns false.
// Saves the Twitch fields if they were submitted. Returns true when connected
// with a Client ID and Secret saved.
bool wifiConnectOrSetup(Settings& s, bool forcePortal);
