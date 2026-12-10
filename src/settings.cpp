#include "settings.h"

#include <Preferences.h>

namespace {
constexpr const char* NS = "onair";
constexpr const char* DEFAULT_USER = "bbreadman";
}  // namespace

bool settingsLoad(Settings& s) {
  Preferences p;
  p.begin(NS, false);  // read-write so a first boot doesn't log a "namespace not found" error
  s.username = p.getString("user", DEFAULT_USER).c_str();
  s.clientId = p.getString("cid", "").c_str();
  s.clientSecret = p.getString("csec", "").c_str();
  p.end();
  if (s.username.empty()) s.username = DEFAULT_USER;
  return !s.clientId.empty() && !s.clientSecret.empty();
}

void settingsSave(const Settings& s) {
  Preferences p;
  p.begin(NS, false);
  p.putString("user", s.username.c_str());
  p.putString("cid", s.clientId.c_str());
  p.putString("csec", s.clientSecret.c_str());
  p.end();
}
