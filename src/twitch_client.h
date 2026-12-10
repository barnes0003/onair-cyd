#pragma once
#include <string>

#include "settings.h"
#include "twitch_parse.h"

// HTTPS calls to Twitch. Certificates are verified against the roots in twitch_ca.h.

// POST https://id.twitch.tv/oauth2/token (client-credentials flow). True on success.
bool twitchFetchToken(const Settings& s, TokenInfo& out);

// GET https://api.twitch.tv/helix/streams?user_login=<username>.
// Returns the HTTP status (200, 401, ...), a negative value on a connection/TLS failure,
// or TWITCH_BAD_RESPONSE if a 200 response couldn't be parsed. Fills `out` only on 200.
constexpr int TWITCH_BAD_RESPONSE = -100;
int twitchFetchStream(const Settings& s, const std::string& token, StreamInfo& out);
