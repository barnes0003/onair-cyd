#include "twitch_client.h"

#include <HTTPClient.h>
#include <WiFiClientSecure.h>

#include <cctype>

#include "twitch_ca.h"

namespace {

constexpr uint32_t HTTP_TIMEOUT_MS = 10000;

std::string urlEncode(const std::string& in) {
  static const char* hex = "0123456789ABCDEF";
  std::string out;
  for (unsigned char c : in) {
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
      out += static_cast<char>(c);
    } else {
      out += '%';
      out += hex[c >> 4];
      out += hex[c & 0x0F];
    }
  }
  return out;
}

}  // namespace

bool twitchFetchToken(const Settings& s, TokenInfo& out) {
  WiFiClientSecure client;
  client.setCACert(TWITCH_ROOT_CA);  // verify Twitch's certificate (never setInsecure)
  HTTPClient http;
  http.setTimeout(HTTP_TIMEOUT_MS);
  if (!http.begin(client, "https://id.twitch.tv/oauth2/token")) return false;

  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  std::string body = "client_id=" + urlEncode(s.clientId) +
                     "&client_secret=" + urlEncode(s.clientSecret) +
                     "&grant_type=client_credentials";
  const int code = http.POST(reinterpret_cast<uint8_t*>(&body[0]), body.size());

  bool ok = false;
  if (code == 200) {
    const String resp = http.getString();
    ok = parseToken(resp.c_str(), out);
  }
  http.end();
  Serial.printf("Twitch token request: HTTP %d%s\n", code, ok ? "" : " (failed)");
  return ok;
}

int twitchFetchStream(const Settings& s, const std::string& token, StreamInfo& out) {
  WiFiClientSecure client;
  client.setCACert(TWITCH_ROOT_CA);
  HTTPClient http;
  http.setTimeout(HTTP_TIMEOUT_MS);
  const std::string url = "https://api.twitch.tv/helix/streams?user_login=" + urlEncode(s.username);
  if (!http.begin(client, url.c_str())) return HTTPC_ERROR_CONNECTION_REFUSED;

  http.addHeader("Client-Id", s.clientId.c_str());
  http.addHeader("Authorization", ("Bearer " + token).c_str());
  int code = http.GET();

  if (code == 200) {
    const String resp = http.getString();
    StreamInfo parsed;
    if (parseStreams(resp.c_str(), parsed)) {
      out = parsed;
    } else {
      code = TWITCH_BAD_RESPONSE;
    }
  }
  http.end();
  return code;
}
