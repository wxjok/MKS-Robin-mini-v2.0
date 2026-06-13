/**
 * Unit tests for numtostr (libs/numtostr.h / numtostr.cpp)
 *
 * We re-implement the conversion functions in a self-contained way
 * by including the source with stubs for Marlin dependencies.
 */
#include "test_harness.h"
#include "marlin_stubs.h"

/* ---- Pull the numtostr source directly ----
 * We need to provide the macros and ui8_to_percent it uses.
 * The source uses: #include "numtostr.h", #include "../inc/MarlinConfigPre.h",
 * #include "../core/utility.h"
 * We redirect these with our stubs.
 */

/* Provide the conversion buffer and macros used by numtostr.cpp */
static char conv[8] = { 0 };

#define DIGIT(n) ('0' + (n))
#define DIGIMOD(n, f) DIGIT((n)/(f) % 10)
#define RJDIGIT(n, f) ((n) >= (f) ? DIGIMOD(n, f) : ' ')
#define MINUSOR(n, alt) (n >= 0 ? (alt) : (n = -n, '-'))

/* Provide the function declarations */
const char* ui8tostr4pct(const uint8_t i);
const char* ui8tostr3(const uint8_t i);
const char* i8tostr3(const int8_t x);
const char* ui16tostr5(const uint16_t xx);
const char* ui16tostr4(const uint16_t xx);
const char* ui16tostr3(const uint16_t xx);
const char* i16tostr3(const int16_t x);
const char* i16tostr3left(const int16_t i);
const char* i16tostr4sign(const int16_t i);
const char* ftostr12ns(const float &f);
const char* ftostr52(const float &f);
const char* ftostr42_52(const float &f);
const char* ftostr41sign(const float &f);
const char* ftostr43sign(const float &f, char plus=' ');
const char* ftostr54sign(const float &f, char plus=' ');
const char* ftostr5rj(const float &f);
const char* ftostr51sign(const float &f);
const char* ftostr52sign(const float &f);
const char* ftostr51rj(const float &f);
const char* ftostr52sp(const float &f);

/* ---- Implementations (inlined from numtostr.cpp) ---- */

const char* ui8tostr4pct(const uint8_t i) {
  const uint8_t n = ui8_to_percent(i);
  conv[3] = RJDIGIT(n, 100);
  conv[4] = RJDIGIT(n, 10);
  conv[5] = DIGIMOD(n, 1);
  conv[6] = '%';
  return &conv[3];
}

const char* ui8tostr3(const uint8_t i) {
  conv[4] = RJDIGIT(i, 100);
  conv[5] = RJDIGIT(i, 10);
  conv[6] = DIGIMOD(i, 1);
  return &conv[4];
}

const char* i8tostr3(const int8_t x) {
  int xx = x;
  conv[4] = MINUSOR(xx, RJDIGIT(xx, 100));
  conv[5] = RJDIGIT(xx, 10);
  conv[6] = DIGIMOD(xx, 1);
  return &conv[4];
}

const char* ui16tostr5(const uint16_t xx) {
  conv[2] = RJDIGIT(xx, 10000);
  conv[3] = RJDIGIT(xx, 1000);
  conv[4] = RJDIGIT(xx, 100);
  conv[5] = RJDIGIT(xx, 10);
  conv[6] = DIGIMOD(xx, 1);
  return &conv[2];
}

const char* ui16tostr4(const uint16_t xx) {
  conv[3] = RJDIGIT(xx, 1000);
  conv[4] = RJDIGIT(xx, 100);
  conv[5] = RJDIGIT(xx, 10);
  conv[6] = DIGIMOD(xx, 1);
  return &conv[3];
}

const char* ui16tostr3(const uint16_t xx) {
  conv[4] = RJDIGIT(xx, 100);
  conv[5] = RJDIGIT(xx, 10);
  conv[6] = DIGIMOD(xx, 1);
  return &conv[4];
}

const char* i16tostr3(const int16_t x) {
  int xx = x;
  conv[4] = MINUSOR(xx, RJDIGIT(xx, 100));
  conv[5] = RJDIGIT(xx, 10);
  conv[6] = DIGIMOD(xx, 1);
  return &conv[4];
}

const char* i16tostr3left(const int16_t i) {
  char *str = &conv[6];
  *str = DIGIMOD(i, 1);
  if (i >= 10) {
    *(--str) = DIGIMOD(i, 10);
    if (i >= 100)
      *(--str) = DIGIMOD(i, 100);
  }
  return str;
}

const char* i16tostr4sign(const int16_t i) {
  const bool neg = i < 0;
  const int ii = neg ? -i : i;
  if (i >= 1000) {
    conv[3] = DIGIMOD(ii, 1000);
    conv[4] = DIGIMOD(ii, 100);
    conv[5] = DIGIMOD(ii, 10);
  }
  else if (ii >= 100) {
    conv[3] = neg ? '-' : ' ';
    conv[4] = DIGIMOD(ii, 100);
    conv[5] = DIGIMOD(ii, 10);
  }
  else {
    conv[3] = ' ';
    conv[4] = ' ';
    if (ii >= 10) {
      conv[4] = neg ? '-' : ' ';
      conv[5] = DIGIMOD(ii, 10);
    }
    else {
      conv[5] = neg ? '-' : ' ';
    }
  }
  conv[6] = DIGIMOD(ii, 1);
  return &conv[3];
}

const char* ftostr12ns(const float &f) {
  const long i = ((f < 0 ? -f : f) * 1000 + 5) / 10;
  conv[3] = DIGIMOD(i, 100);
  conv[4] = '.';
  conv[5] = DIGIMOD(i, 10);
  conv[6] = DIGIMOD(i, 1);
  return &conv[3];
}

const char* ftostr52(const float &f) {
  long i = (f * 1000 + (f < 0 ? -5: 5)) / 10;
  conv[1] = MINUSOR(i, DIGIMOD(i, 10000));
  conv[2] = DIGIMOD(i, 1000);
  conv[3] = DIGIMOD(i, 100);
  conv[4] = '.';
  conv[5] = DIGIMOD(i, 10);
  conv[6] = DIGIMOD(i, 1);
  return &conv[1];
}

const char* ftostr42_52(const float &f) {
  if (f <= -10 || f >= 100) return ftostr52(f);
  long i = (f * 1000 + (f < 0 ? -5: 5)) / 10;
  conv[2] = (f >= 0 && f < 10) ? ' ' : MINUSOR(i, DIGIMOD(i, 1000));
  conv[3] = DIGIMOD(i, 100);
  conv[4] = '.';
  conv[5] = DIGIMOD(i, 10);
  conv[6] = DIGIMOD(i, 1);
  return &conv[2];
}

const char* ftostr41sign(const float &f) {
  int i = (f * 100 + (f < 0 ? -5: 5)) / 10;
  conv[1] = MINUSOR(i, '+');
  conv[2] = DIGIMOD(i, 1000);
  conv[3] = DIGIMOD(i, 100);
  conv[4] = DIGIMOD(i, 10);
  conv[5] = '.';
  conv[6] = DIGIMOD(i, 1);
  return &conv[1];
}

const char* ftostr43sign(const float &f, char plus) {
  long i = (f * 10000 + (f < 0 ? -5: 5)) / 10;
  conv[1] = i ? MINUSOR(i, plus) : ' ';
  conv[2] = DIGIMOD(i, 1000);
  conv[3] = '.';
  conv[4] = DIGIMOD(i, 100);
  conv[5] = DIGIMOD(i, 10);
  conv[6] = DIGIMOD(i, 1);
  return &conv[1];
}

const char* ftostr54sign(const float &f, char plus) {
  long i = (f * 100000 + (f < 0 ? -5: 5)) / 10;
  conv[0] = i ? MINUSOR(i, plus) : ' ';
  conv[1] = DIGIMOD(i, 10000);
  conv[2] = '.';
  conv[3] = DIGIMOD(i, 1000);
  conv[4] = DIGIMOD(i, 100);
  conv[5] = DIGIMOD(i, 10);
  conv[6] = DIGIMOD(i, 1);
  return &conv[0];
}

const char* ftostr5rj(const float &f) {
  const long i = ((f < 0 ? -f : f) * 10 + 5) / 10;
  return ui16tostr5(i);
}

const char* ftostr51sign(const float &f) {
  long i = (f * 100 + (f < 0 ? -5: 5)) / 10;
  conv[0] = MINUSOR(i, '+');
  conv[1] = DIGIMOD(i, 10000);
  conv[2] = DIGIMOD(i, 1000);
  conv[3] = DIGIMOD(i, 100);
  conv[4] = DIGIMOD(i, 10);
  conv[5] = '.';
  conv[6] = DIGIMOD(i, 1);
  return conv;
}

const char* ftostr52sign(const float &f) {
  long i = (f * 1000 + (f < 0 ? -5: 5)) / 10;
  conv[0] = MINUSOR(i, '+');
  conv[1] = DIGIMOD(i, 10000);
  conv[2] = DIGIMOD(i, 1000);
  conv[3] = DIGIMOD(i, 100);
  conv[4] = '.';
  conv[5] = DIGIMOD(i, 10);
  conv[6] = DIGIMOD(i, 1);
  return conv;
}

const char* ftostr51rj(const float &f) {
  const long i = ((f < 0 ? -f : f) * 100 + 5) / 10;
  conv[0] = ' ';
  conv[1] = RJDIGIT(i, 10000);
  conv[2] = RJDIGIT(i, 1000);
  conv[3] = RJDIGIT(i, 100);
  conv[4] = DIGIMOD(i, 10);
  conv[5] = '.';
  conv[6] = DIGIMOD(i, 1);
  return conv;
}

const char* ftostr52sp(const float &f) {
  long i = (f * 1000 + (f < 0 ? -5: 5)) / 10;
  uint8_t dig;
  conv[0] = MINUSOR(i, ' ');
  conv[1] = RJDIGIT(i, 10000);
  conv[2] = RJDIGIT(i, 1000);
  conv[3] = DIGIMOD(i, 100);

  if ((dig = i % 10)) {
    conv[4] = '.';
    conv[5] = DIGIMOD(i, 10);
    conv[6] = DIGIT(dig);
  }
  else {
    if ((dig = (i / 10) % 10)) {
      conv[4] = '.';
      conv[5] = DIGIT(dig);
    }
    else
      conv[4] = conv[5] = ' ';
    conv[6] = ' ';
  }
  return conv;
}

/* ================================================================== */
/*                            TESTS                                    */
/* ================================================================== */

static void test_ui8tostr3_zero() {
  TEST_ASSERT_STR_EQUAL("  0", ui8tostr3(0));
}

static void test_ui8tostr3_mid() {
  TEST_ASSERT_STR_EQUAL(" 42", ui8tostr3(42));
}

static void test_ui8tostr3_max() {
  TEST_ASSERT_STR_EQUAL("255", ui8tostr3(255));
}

static void test_i8tostr3_positive() {
  TEST_ASSERT_STR_EQUAL("127", i8tostr3(127));
}

static void test_i8tostr3_negative() {
  const char *s = i8tostr3(-5);
  TEST_ASSERT(s[0] == '-');
  // Should contain the digit 5
  TEST_ASSERT(s[2] == '5');
}

static void test_i8tostr3_zero() {
  TEST_ASSERT_STR_EQUAL("  0", i8tostr3(0));
}

static void test_ui16tostr5_zero() {
  TEST_ASSERT_STR_EQUAL("    0", ui16tostr5(0));
}

static void test_ui16tostr5_max() {
  TEST_ASSERT_STR_EQUAL("65535", ui16tostr5(65535));
}

static void test_ui16tostr4_mid() {
  TEST_ASSERT_STR_EQUAL("1234", ui16tostr4(1234));
}

static void test_ui16tostr3_small() {
  TEST_ASSERT_STR_EQUAL("  7", ui16tostr3(7));
}

static void test_i16tostr3_positive() {
  TEST_ASSERT_STR_EQUAL(" 99", i16tostr3(99));
}

static void test_i16tostr3_negative() {
  const char *s = i16tostr3(-5);
  TEST_ASSERT(s[0] == '-');
  TEST_ASSERT(s[2] == '5');
}

static void test_i16tostr3left_single() {
  TEST_ASSERT_STR_EQUAL("7", i16tostr3left(7));
}

static void test_i16tostr3left_double() {
  TEST_ASSERT_STR_EQUAL("42", i16tostr3left(42));
}

static void test_i16tostr3left_triple() {
  TEST_ASSERT_STR_EQUAL("123", i16tostr3left(123));
}

static void test_i16tostr4sign_positive() {
  TEST_ASSERT_STR_EQUAL("1234", i16tostr4sign(1234));
}

static void test_i16tostr4sign_negative() {
  TEST_ASSERT_STR_EQUAL("-123", i16tostr4sign(-123));
}

static void test_i16tostr4sign_small_negative() {
  const char *s = i16tostr4sign(-5);
  TEST_ASSERT(s[0] == ' ');
  TEST_ASSERT(s[1] == ' ');
  TEST_ASSERT(s[2] == '-');
  TEST_ASSERT(s[3] == '5');
}

static void test_ftostr12ns() {
  const char *s = ftostr12ns(1.23f);
  TEST_ASSERT(s[0] == '1');
  TEST_ASSERT(s[1] == '.');
  TEST_ASSERT(s[2] == '2');
  TEST_ASSERT(s[3] == '3');
}

static void test_ftostr41sign_positive() {
  const char *s = ftostr41sign(123.4f);
  TEST_ASSERT(s[0] == '+');
}

static void test_ftostr41sign_negative() {
  const char *s = ftostr41sign(-12.3f);
  TEST_ASSERT(s[0] == '-');
}

static void test_ftostr43sign_positive() {
  const char *s = ftostr43sign(1.234f);
  TEST_ASSERT(s[1] == '1');
  TEST_ASSERT(s[2] == '.');
}

static void test_ftostr43sign_zero() {
  const char *s = ftostr43sign(0.0f);
  TEST_ASSERT(s[0] == ' ');
}

static void test_ftostr52sign_positive() {
  const char *s = ftostr52sign(12.34f);
  TEST_ASSERT(s[0] == '+');
}

static void test_ftostr52sign_negative() {
  const char *s = ftostr52sign(-12.34f);
  TEST_ASSERT(s[0] == '-');
}

static void test_ui8tostr4pct_zero() {
  const char *s = ui8tostr4pct(0);
  TEST_ASSERT(s[strlen(s)-1] == '%');
}

static void test_ui8tostr4pct_max() {
  const char *s = ui8tostr4pct(255);
  TEST_ASSERT_STR_EQUAL("100%", s);
}

/* ------------------------------------------------------------------ */

int main() {
  printf("=== Numtostr Tests ===\n");
  RUN_TEST(test_ui8tostr3_zero);
  RUN_TEST(test_ui8tostr3_mid);
  RUN_TEST(test_ui8tostr3_max);
  RUN_TEST(test_i8tostr3_positive);
  RUN_TEST(test_i8tostr3_negative);
  RUN_TEST(test_i8tostr3_zero);
  RUN_TEST(test_ui16tostr5_zero);
  RUN_TEST(test_ui16tostr5_max);
  RUN_TEST(test_ui16tostr4_mid);
  RUN_TEST(test_ui16tostr3_small);
  RUN_TEST(test_i16tostr3_positive);
  RUN_TEST(test_i16tostr3_negative);
  RUN_TEST(test_i16tostr3left_single);
  RUN_TEST(test_i16tostr3left_double);
  RUN_TEST(test_i16tostr3left_triple);
  RUN_TEST(test_i16tostr4sign_positive);
  RUN_TEST(test_i16tostr4sign_negative);
  RUN_TEST(test_i16tostr4sign_small_negative);
  RUN_TEST(test_ftostr12ns);
  RUN_TEST(test_ftostr41sign_positive);
  RUN_TEST(test_ftostr41sign_negative);
  RUN_TEST(test_ftostr43sign_positive);
  RUN_TEST(test_ftostr43sign_zero);
  RUN_TEST(test_ftostr52sign_positive);
  RUN_TEST(test_ftostr52sign_negative);
  RUN_TEST(test_ui8tostr4pct_zero);
  RUN_TEST(test_ui8tostr4pct_max);
  return test_summary();
}
