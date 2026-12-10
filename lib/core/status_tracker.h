#pragma once
#include <cstdint>

#include "twitch_parse.h"

// Decides what the sign shows from a stream of poll results.
// - A good poll sets the state and clears the warning.
// - A failed poll keeps the last state and raises the warning.
// - After failTimeoutMs of continuous failures (measured from the first failure
//   after the last good poll), the sign falls back to OFF so it never sticks on ON.
class StatusTracker {
 public:
  explicit StatusTracker(uint32_t failTimeoutMs = 300000);
  void onSuccess(const StreamInfo& s, uint32_t nowMs);
  void onFailure(uint32_t nowMs);
  bool live() const;
  bool warning() const;
  const StreamInfo& info() const;

 private:
  uint32_t failTimeoutMs_;
  StreamInfo info_;
  bool failing_ = false;
  uint32_t firstFailMs_ = 0;
};
