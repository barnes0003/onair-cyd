#include <unity.h>
#include "format.h"

void setUp() {}
void tearDown() {}

void test_uptime_formats() {
  TEST_ASSERT_EQUAL_STRING("0h00m", formatUptime(0).c_str());
  TEST_ASSERT_EQUAL_STRING("0h05m", formatUptime(5 * 60 + 59).c_str());
  TEST_ASSERT_EQUAL_STRING("22h43m", formatUptime(22 * 3600 + 43 * 60).c_str());
  TEST_ASSERT_EQUAL_STRING("123h00m", formatUptime(123 * 3600).c_str());
  TEST_ASSERT_EQUAL_STRING("---", formatUptime(-1).c_str());
}

void test_viewers_formats() {
  TEST_ASSERT_EQUAL_STRING("0", formatViewers(0).c_str());
  TEST_ASSERT_EQUAL_STRING("999", formatViewers(999).c_str());
  TEST_ASSERT_EQUAL_STRING("1,234", formatViewers(1234).c_str());
  TEST_ASSERT_EQUAL_STRING("1,000,000", formatViewers(1000000).c_str());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_uptime_formats);
  RUN_TEST(test_viewers_formats);
  return UNITY_END();
}
