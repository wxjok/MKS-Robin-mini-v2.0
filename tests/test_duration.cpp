/**
 * Unit tests for duration_t (libs/duration_t.h)
 *
 * duration_t depends on Marduino.h → Arduino.h. We replicate the
 * struct here with our stubs instead of trying to include the
 * original header.
 */
#include "test_harness.h"
#include "marlin_stubs.h"

/* ---- Replicated from duration_t.h with stubs applied ---- */

struct duration_t {
  uint32_t value;

  duration_t() : duration_t(0) {}
  duration_t(uint32_t const &seconds) { this->value = seconds; }

  bool operator==(const uint32_t &value) const { return (this->value == value); }
  bool operator!=(const uint32_t &value) const { return !this->operator==(value); }

  inline uint8_t year() const { return this->day() / 365; }
  inline uint16_t day() const { return this->hour() / 24; }
  inline uint32_t hour() const { return this->minute() / 60; }
  inline uint32_t minute() const { return this->second() / 60; }
  inline uint32_t second() const { return this->value; }

  char* toString(char * const buffer) const {
    int y = this->year(),
        d = this->day() % 365,
        h = this->hour() % 24,
        m = this->minute() % 60,
        s = this->second() % 60;

    if (y) sprintf(buffer, "%iy %id %ih %im %is", y, d, h, m, s);
    else if (d) sprintf(buffer, "%id %ih %im %is", d, h, m, s);
    else if (h) sprintf(buffer, "%ih %im %is", h, m, s);
    else if (m) sprintf(buffer, "%im %is", m, s);
    else sprintf(buffer, "%is", s);
    return buffer;
  }

  uint8_t toDigital(char *buffer, bool with_days=false) const {
    uint16_t h = uint16_t(this->hour()),
             m = uint16_t(this->minute() % 60UL);
    if (with_days) {
      uint16_t d = this->day();
      sprintf(buffer, "%hud %02hu:%02hu", d, (uint16_t)(h % 24), m);
      return d >= 10 ? 9 : 8;
    }
    else if (h < 100) {
      sprintf(buffer, "%02hu:%02hu", h, m);
      return 5;
    }
    else {
      sprintf(buffer, "%hu:%02hu", h, m);
      return 6;
    }
  }
};

/* ================================================================== */

static void test_default_constructor() {
  duration_t d;
  TEST_ASSERT_EQUAL(0, (int)d.value);
}

static void test_value_constructor() {
  duration_t d(3661);
  TEST_ASSERT_EQUAL(3661, (int)d.value);
}

static void test_equality() {
  duration_t d(100);
  TEST_ASSERT(d == 100);
  TEST_ASSERT(!(d == 99));
}

static void test_inequality() {
  duration_t d(100);
  TEST_ASSERT(d != 99);
  TEST_ASSERT(!(d != 100));
}

static void test_second() {
  duration_t d(42);
  TEST_ASSERT_EQUAL(42, (int)d.second());
}

static void test_minute() {
  duration_t d(125);  // 2m 5s
  TEST_ASSERT_EQUAL(2, (int)d.minute());
}

static void test_hour() {
  duration_t d(7200);  // 2 hours
  TEST_ASSERT_EQUAL(2, (int)d.hour());
}

static void test_day() {
  duration_t d(86400 * 3);  // 3 days
  TEST_ASSERT_EQUAL(3, (int)d.day());
}

static void test_year() {
  duration_t d(86400 * 365 * 2);  // 2 years
  TEST_ASSERT_EQUAL(2, (int)d.year());
}

static void test_toString_seconds_only() {
  duration_t d(45);
  char buf[22];
  d.toString(buf);
  TEST_ASSERT_STR_EQUAL("45s", buf);
}

static void test_toString_minutes_seconds() {
  duration_t d(125);  // 2m 5s
  char buf[22];
  d.toString(buf);
  TEST_ASSERT_STR_EQUAL("2m 5s", buf);
}

static void test_toString_hours_minutes_seconds() {
  duration_t d(3661);  // 1h 1m 1s
  char buf[22];
  d.toString(buf);
  TEST_ASSERT_STR_EQUAL("1h 1m 1s", buf);
}

static void test_toString_days() {
  duration_t d(86400 + 3600 + 60 + 1);  // 1d 1h 1m 1s
  char buf[22];
  d.toString(buf);
  TEST_ASSERT_STR_EQUAL("1d 1h 1m 1s", buf);
}

static void test_toString_years() {
  uint32_t secs = 86400 * 365 + 86400 + 3600 + 60 + 1;
  duration_t d(secs);
  char buf[22];
  d.toString(buf);
  TEST_ASSERT_STR_EQUAL("1y 1d 1h 1m 1s", buf);
}

static void test_toString_zero() {
  duration_t d(0);
  char buf[22];
  d.toString(buf);
  TEST_ASSERT_STR_EQUAL("0s", buf);
}

static void test_toDigital_short() {
  duration_t d(3661);  // 1h 1m
  char buf[10];
  uint8_t len = d.toDigital(buf);
  TEST_ASSERT_STR_EQUAL("01:01", buf);
  TEST_ASSERT_EQUAL(5, len);
}

static void test_toDigital_with_days() {
  duration_t d(86400 + 3600 * 12 + 60 * 33);  // 1d 12:33
  char buf[10];
  uint8_t len = d.toDigital(buf, true);
  TEST_ASSERT(len == 8 || len == 9);
}

static void test_toDigital_large_hours() {
  duration_t d(3600 * 150 + 60 * 30);  // 150:30
  char buf[10];
  uint8_t len = d.toDigital(buf);
  TEST_ASSERT_EQUAL(6, len);
}

static void test_toDigital_zero() {
  duration_t d(0);
  char buf[10];
  uint8_t len = d.toDigital(buf);
  TEST_ASSERT_STR_EQUAL("00:00", buf);
  TEST_ASSERT_EQUAL(5, len);
}

static void test_minute_boundary() {
  duration_t d(60);
  TEST_ASSERT_EQUAL(1, (int)d.minute());
  TEST_ASSERT_EQUAL(0, (int)d.hour());
  char buf[22];
  d.toString(buf);
  TEST_ASSERT_STR_EQUAL("1m 0s", buf);
}

static void test_hour_boundary() {
  duration_t d(3600);
  TEST_ASSERT_EQUAL(1, (int)d.hour());
  TEST_ASSERT_EQUAL(0, (int)d.day());
  char buf[22];
  d.toString(buf);
  TEST_ASSERT_STR_EQUAL("1h 0m 0s", buf);
}

/* ------------------------------------------------------------------ */

int main() {
  printf("=== duration_t Tests ===\n");
  RUN_TEST(test_default_constructor);
  RUN_TEST(test_value_constructor);
  RUN_TEST(test_equality);
  RUN_TEST(test_inequality);
  RUN_TEST(test_second);
  RUN_TEST(test_minute);
  RUN_TEST(test_hour);
  RUN_TEST(test_day);
  RUN_TEST(test_year);
  RUN_TEST(test_toString_seconds_only);
  RUN_TEST(test_toString_minutes_seconds);
  RUN_TEST(test_toString_hours_minutes_seconds);
  RUN_TEST(test_toString_days);
  RUN_TEST(test_toString_years);
  RUN_TEST(test_toString_zero);
  RUN_TEST(test_toDigital_short);
  RUN_TEST(test_toDigital_with_days);
  RUN_TEST(test_toDigital_large_hours);
  RUN_TEST(test_toDigital_zero);
  RUN_TEST(test_minute_boundary);
  RUN_TEST(test_hour_boundary);
  return test_summary();
}
