#include "format.h"

#include <cstdio>

std::string formatUptime(int64_t seconds) {
  if (seconds < 0) return "---";
  const int64_t hours = seconds / 3600;
  const int64_t minutes = (seconds % 3600) / 60;
  char buf[24];
  snprintf(buf, sizeof(buf), "%lldh%02lldm", (long long)hours, (long long)minutes);
  return buf;
}

std::string formatViewers(uint32_t n) {
  std::string digits = std::to_string(n);
  std::string out;
  int count = 0;
  for (int i = (int)digits.size() - 1; i >= 0; --i) {
    out.insert(out.begin(), digits[i]);
    if (++count % 3 == 0 && i > 0) out.insert(out.begin(), ',');
  }
  return out;
}
