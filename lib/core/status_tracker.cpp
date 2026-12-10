#include "status_tracker.h"

StatusTracker::StatusTracker(uint32_t failTimeoutMs) : failTimeoutMs_(failTimeoutMs) {}

void StatusTracker::onSuccess(const StreamInfo& s, uint32_t /*nowMs*/) {
  info_ = s;
  failing_ = false;
}

void StatusTracker::onFailure(uint32_t nowMs) {
  if (!failing_) {
    failing_ = true;
    firstFailMs_ = nowMs;
  }
  // Unsigned subtraction keeps working when millis() wraps around.
  if (static_cast<uint32_t>(nowMs - firstFailMs_) >= failTimeoutMs_) {
    info_ = StreamInfo{};
  }
}

bool StatusTracker::live() const { return info_.live; }

bool StatusTracker::warning() const { return failing_; }

const StreamInfo& StatusTracker::info() const { return info_; }
