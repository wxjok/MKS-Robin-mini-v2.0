/**
 * Minimal unit-test harness for host-side Marlin tests.
 * No external dependencies required.
 */
#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

static int g_tests_run    = 0;
static int g_tests_passed = 0;
static int g_tests_failed = 0;

#define TEST_ASSERT(expr)                                                    \
  do {                                                                       \
    ++g_tests_run;                                                           \
    if (expr) {                                                              \
      ++g_tests_passed;                                                      \
    } else {                                                                 \
      ++g_tests_failed;                                                      \
      printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr);              \
    }                                                                        \
  } while (0)

#define TEST_ASSERT_EQUAL(expected, actual)                                   \
  do {                                                                       \
    ++g_tests_run;                                                           \
    if ((expected) == (actual)) {                                             \
      ++g_tests_passed;                                                      \
    } else {                                                                 \
      ++g_tests_failed;                                                      \
      printf("  FAIL %s:%d: expected %d, got %d\n",                          \
             __FILE__, __LINE__, (int)(expected), (int)(actual));             \
    }                                                                        \
  } while (0)

#define TEST_ASSERT_EQUAL_HEX(expected, actual)                              \
  do {                                                                       \
    ++g_tests_run;                                                           \
    if ((expected) == (actual)) {                                             \
      ++g_tests_passed;                                                      \
    } else {                                                                 \
      ++g_tests_failed;                                                      \
      printf("  FAIL %s:%d: expected 0x%04X, got 0x%04X\n",                  \
             __FILE__, __LINE__, (unsigned)(expected), (unsigned)(actual));   \
    }                                                                        \
  } while (0)

#define TEST_ASSERT_STR_EQUAL(expected, actual)                              \
  do {                                                                       \
    ++g_tests_run;                                                           \
    if (strcmp((expected), (actual)) == 0) {                                  \
      ++g_tests_passed;                                                      \
    } else {                                                                 \
      ++g_tests_failed;                                                      \
      printf("  FAIL %s:%d: expected \"%s\", got \"%s\"\n",                  \
             __FILE__, __LINE__, (expected), (actual));                       \
    }                                                                        \
  } while (0)

#define TEST_ASSERT_FLOAT_NEAR(expected, actual, tol)                        \
  do {                                                                       \
    ++g_tests_run;                                                           \
    if (fabs((double)(expected) - (double)(actual)) <= (double)(tol)) {      \
      ++g_tests_passed;                                                      \
    } else {                                                                 \
      ++g_tests_failed;                                                      \
      printf("  FAIL %s:%d: expected %f, got %f (tol %f)\n",                 \
             __FILE__, __LINE__,                                             \
             (double)(expected), (double)(actual), (double)(tol));            \
    }                                                                        \
  } while (0)

#define RUN_TEST(fn)                                                         \
  do {                                                                       \
    printf("  [TEST] " #fn "\n");                                            \
    fn();                                                                    \
  } while (0)

inline int test_summary() {
  printf("\n========================================\n");
  printf("Tests run: %d  |  Passed: %d  |  Failed: %d\n",
         g_tests_run, g_tests_passed, g_tests_failed);
  printf("========================================\n");
  return g_tests_failed ? 1 : 0;
}
