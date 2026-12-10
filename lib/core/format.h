#pragma once
#include <cstdint>
#include <string>

// Stream uptime as "<hours>h<two-digit minutes>m", e.g. "22h43m", "0h05m".
// Negative seconds mean "unknown" and return "---".
std::string formatUptime(int64_t seconds);

// Viewer count with thousands separators, e.g. "1,234".
std::string formatViewers(uint32_t n);
