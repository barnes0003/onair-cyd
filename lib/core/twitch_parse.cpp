#include "twitch_parse.h"

#include <ArduinoJson.h>
#include <cstdio>
#include <cstring>

namespace {

// Days since 1970-01-01 for a proleptic Gregorian date (Howard Hinnant's days_from_civil).
int64_t daysFromCivil(int64_t y, unsigned m, unsigned d) {
  y -= m <= 2;
  const int64_t era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = static_cast<unsigned>(y - era * 400);
  const unsigned doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + static_cast<int64_t>(doe) - 719468;
}

}  // namespace

int64_t parseIso8601Utc(const char* s) {
  if (s == nullptr || std::strlen(s) != 20) return -1;
  int y, mo, d, h, mi, se;
  char z = 0;
  if (std::sscanf(s, "%4d-%2d-%2dT%2d:%2d:%2d%c", &y, &mo, &d, &h, &mi, &se, &z) != 7 || z != 'Z') {
    return -1;
  }
  if (mo < 1 || mo > 12 || d < 1 || d > 31 || h > 23 || mi > 59 || se > 60) return -1;
  return daysFromCivil(y, mo, d) * 86400 + h * 3600 + mi * 60 + se;
}

bool parseStreams(const char* json, StreamInfo& out) {
  // Keep only the fields we use, so a big response doesn't eat the ESP32's RAM.
  JsonDocument filter;
  filter["data"][0]["viewer_count"] = true;
  filter["data"][0]["started_at"] = true;

  JsonDocument doc;
  if (deserializeJson(doc, json, DeserializationOption::Filter(filter))) return false;

  JsonArrayConst data = doc["data"].as<JsonArrayConst>();
  if (data.isNull()) return false;

  out = StreamInfo{};
  if (data.size() == 0) return true;  // offline

  JsonObjectConst stream = data[0];
  out.live = true;
  out.viewers = stream["viewer_count"] | 0u;
  out.startedAt = parseIso8601Utc(stream["started_at"] | "");
  return true;
}

bool parseToken(const char* json, TokenInfo& out) {
  JsonDocument doc;
  if (deserializeJson(doc, json)) return false;

  const char* token = doc["access_token"];
  if (token == nullptr || *token == '\0') return false;

  out.accessToken = token;
  out.expiresIn = doc["expires_in"] | 0u;
  return true;
}
