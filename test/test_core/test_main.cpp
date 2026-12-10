#include <unity.h>
#include "format.h"
#include "twitch_parse.h"
#include "status_tracker.h"
#include "hold_detector.h"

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

void test_parse_live() {
  StreamInfo s;
  TEST_ASSERT_TRUE(parseStreams(R"({"data":[{"user_login":"bbreadman","viewer_count":1234,"started_at":"2026-12-09T01:00:00Z"}],"pagination":{}})", s));
  TEST_ASSERT_TRUE(s.live);
  TEST_ASSERT_EQUAL_UINT32(1234, s.viewers);
  TEST_ASSERT_EQUAL_INT64(1796778000, s.startedAt);
}

void test_parse_offline() {
  StreamInfo s{true, 5, 5};
  TEST_ASSERT_TRUE(parseStreams(R"({"data":[],"pagination":{}})", s));
  TEST_ASSERT_FALSE(s.live);
}

void test_parse_garbage() {
  StreamInfo s;
  TEST_ASSERT_FALSE(parseStreams("<html>oops</html>", s));
  TEST_ASSERT_FALSE(parseStreams(R"({"error":"Unauthorized","status":401})", s));
}

void test_parse_bad_started_at() {
  StreamInfo s;
  TEST_ASSERT_TRUE(parseStreams(R"({"data":[{"viewer_count":3,"started_at":"nope"}]})", s));
  TEST_ASSERT_TRUE(s.live);
  TEST_ASSERT_EQUAL_INT64(-1, s.startedAt);
}

void test_parse_token() {
  TokenInfo t;
  TEST_ASSERT_TRUE(parseToken(R"({"access_token":"abc123","expires_in":5011271,"token_type":"bearer"})", t));
  TEST_ASSERT_EQUAL_STRING("abc123", t.accessToken.c_str());
  TEST_ASSERT_EQUAL_UINT32(5011271, t.expiresIn);
  TEST_ASSERT_FALSE(parseToken(R"({"status":403,"message":"invalid client secret"})", t));
}

void test_iso8601() {
  TEST_ASSERT_EQUAL_INT64(0, parseIso8601Utc("1970-01-01T00:00:00Z"));
  TEST_ASSERT_EQUAL_INT64(951782400, parseIso8601Utc("2000-02-29T00:00:00Z"));
  TEST_ASSERT_EQUAL_INT64(-1, parseIso8601Utc("2026-12-09 01:00:00"));
  TEST_ASSERT_EQUAL_INT64(-1, parseIso8601Utc(""));
}

void test_tracker_basic() {
  StatusTracker t;
  TEST_ASSERT_FALSE(t.live());
  t.onSuccess({true, 10, 100}, 1000);
  TEST_ASSERT_TRUE(t.live());
  TEST_ASSERT_FALSE(t.warning());
  t.onFailure(31000);
  TEST_ASSERT_TRUE(t.live());  // keeps last state
  TEST_ASSERT_TRUE(t.warning());
  t.onFailure(31000 + 299999);
  TEST_ASSERT_TRUE(t.live());
  t.onFailure(31000 + 300000);
  TEST_ASSERT_FALSE(t.live());  // fell back to OFF
  TEST_ASSERT_TRUE(t.warning());
  t.onSuccess({false, 0, -1}, 400000);
  TEST_ASSERT_FALSE(t.warning());
}

void test_tracker_failures_from_boot() {
  StatusTracker t;
  t.onFailure(5000);
  TEST_ASSERT_FALSE(t.live());
  TEST_ASSERT_TRUE(t.warning());
}

void test_tracker_rollover() {
  StatusTracker t;
  const uint32_t first = 0xFFFFFF00u + 1000;  // wraps past 0
  t.onSuccess({true, 1, 1}, 0xFFFFFF00u);
  t.onFailure(first);
  t.onFailure(first + 299000);
  TEST_ASSERT_TRUE(t.live());
  t.onFailure(first + 300000);
  TEST_ASSERT_FALSE(t.live());
}

void test_hold() {
  HoldDetector h;
  TEST_ASSERT_FALSE(h.update(true, 0));
  TEST_ASSERT_FALSE(h.update(true, 4999));
  TEST_ASSERT_TRUE(h.update(true, 5000));
  TEST_ASSERT_FALSE(h.update(true, 9000));  // only once per press
  TEST_ASSERT_FALSE(h.update(false, 9100));
  TEST_ASSERT_FALSE(h.update(true, 9200));
  TEST_ASSERT_FALSE(h.update(false, 12000));  // short press never fires
}

void test_hold_rollover() {
  HoldDetector h;
  h.update(true, 0xFFFFF000u);
  TEST_ASSERT_TRUE(h.update(true, 0xFFFFF000u + 5000));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_uptime_formats);
  RUN_TEST(test_viewers_formats);
  RUN_TEST(test_parse_live);
  RUN_TEST(test_parse_offline);
  RUN_TEST(test_parse_garbage);
  RUN_TEST(test_parse_bad_started_at);
  RUN_TEST(test_parse_token);
  RUN_TEST(test_iso8601);
  RUN_TEST(test_tracker_basic);
  RUN_TEST(test_tracker_failures_from_boot);
  RUN_TEST(test_tracker_rollover);
  RUN_TEST(test_hold);
  RUN_TEST(test_hold_rollover);
  return UNITY_END();
}
