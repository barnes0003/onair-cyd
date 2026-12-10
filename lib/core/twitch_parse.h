#pragma once
#include <cstdint>
#include <string>

// One poll result from Twitch's Get Streams endpoint.
struct StreamInfo {
  bool live = false;
  uint32_t viewers = 0;
  int64_t startedAt = -1;  // Unix epoch seconds, -1 if unknown
};

// App access token from Twitch's client-credentials flow.
struct TokenInfo {
  std::string accessToken;
  uint32_t expiresIn = 0;  // seconds
};

// Parses a Get Streams response. Returns false on malformed JSON or a missing
// "data" array. An empty "data" array is a valid "offline" result.
bool parseStreams(const char* json, StreamInfo& out);

// Parses a token response. Returns false if "access_token" is missing.
bool parseToken(const char* json, TokenInfo& out);

// Parses "YYYY-MM-DDTHH:MM:SSZ" into Unix epoch seconds, or -1 if malformed.
int64_t parseIso8601Utc(const char* s);
