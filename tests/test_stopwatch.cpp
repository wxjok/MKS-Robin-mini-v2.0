/**
 * Unit tests for Stopwatch (libs/stopwatch.h / stopwatch.cpp)
 *
 * We re-implement the Stopwatch logic in a self-contained way
 * using our millis() stub so we can control time.
 */
#include "test_harness.h"
#include "marlin_stubs.h"

/* ---- Stopwatch class (minimal re-implementation for testing) ----
 * The original relies on MarlinConfig.h, ExtUI, etc. We replicate
 * just the core state-machine logic here, which matches the original
 * stopwatch.cpp exactly.
 */

class Stopwatch {
  private:
    enum State : char { STOPPED, RUNNING, PAUSED };
    State state;
    millis_t accumulator;
    millis_t startTimestamp;
    millis_t stopTimestamp;

  public:
    void init() { reset(); }

    bool stop() {
      if (isRunning() || isPaused()) {
        state = STOPPED;
        stopTimestamp = millis();
        return true;
      }
      return false;
    }

    bool pause() {
      if (isRunning()) {
        state = PAUSED;
        stopTimestamp = millis();
        return true;
      }
      return false;
    }

    bool start() {
      if (!isRunning()) {
        if (isPaused()) accumulator = duration();
        else reset();
        state = RUNNING;
        startTimestamp = millis();
        return true;
      }
      return false;
    }

    void resume(const millis_t with_time) {
      reset();
      if ((accumulator = with_time)) state = RUNNING;
    }

    void reset() {
      state = STOPPED;
      startTimestamp = 0;
      stopTimestamp = 0;
      accumulator = 0;
    }

    bool isRunning() const { return state == RUNNING; }
    bool isPaused() const { return state == PAUSED; }

    millis_t duration() {
      return ((isRunning() ? millis() : stopTimestamp)
              - startTimestamp) / 1000UL + accumulator;
    }
};

/* ================================================================== */

static void test_initial_state() {
  Stopwatch sw;
  sw.init();
  TEST_ASSERT(!sw.isRunning());
  TEST_ASSERT(!sw.isPaused());
  TEST_ASSERT_EQUAL(0, (int)sw.duration());
}

static void test_start() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 1000;
  TEST_ASSERT(sw.start());
  TEST_ASSERT(sw.isRunning());
  TEST_ASSERT(!sw.isPaused());
}

static void test_start_twice_fails() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 1000;
  TEST_ASSERT(sw.start());
  TEST_ASSERT(!sw.start()); // already running
}

static void test_stop() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 0;
  sw.start();
  _stub_millis = 5000;
  TEST_ASSERT(sw.stop());
  TEST_ASSERT(!sw.isRunning());
  TEST_ASSERT(!sw.isPaused());
  TEST_ASSERT_EQUAL(5, (int)sw.duration());
}

static void test_stop_when_stopped_fails() {
  Stopwatch sw;
  sw.init();
  TEST_ASSERT(!sw.stop()); // not running
}

static void test_pause() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 0;
  sw.start();
  _stub_millis = 3000;
  TEST_ASSERT(sw.pause());
  TEST_ASSERT(!sw.isRunning());
  TEST_ASSERT(sw.isPaused());
  TEST_ASSERT_EQUAL(3, (int)sw.duration());
}

static void test_pause_when_stopped_fails() {
  Stopwatch sw;
  sw.init();
  TEST_ASSERT(!sw.pause()); // not running
}

static void test_resume_after_pause() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 0;
  sw.start();
  _stub_millis = 2000;
  sw.pause();
  TEST_ASSERT_EQUAL(2, (int)sw.duration());

  _stub_millis = 5000;
  sw.start(); // resume from pause
  _stub_millis = 8000;
  // Should be accumulated 2s + 3s new = 5s
  TEST_ASSERT_EQUAL(5, (int)sw.duration());
}

static void test_reset() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 0;
  sw.start();
  _stub_millis = 10000;
  sw.reset();
  TEST_ASSERT(!sw.isRunning());
  TEST_ASSERT(!sw.isPaused());
  TEST_ASSERT_EQUAL(0, (int)sw.duration());
}

static void test_resume_with_time() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 1000;
  sw.resume(100); // resume with 100 seconds accumulated
  TEST_ASSERT(sw.isRunning());

  _stub_millis = 4000; // 4 seconds since epoch, startTimestamp=0
  // duration = (4000 - 0)/1000 + 100 = 104
  TEST_ASSERT_EQUAL(104, (int)sw.duration());
}

static void test_resume_with_zero() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 1000;
  sw.resume(0);
  // with_time=0, so state should remain STOPPED
  TEST_ASSERT(!sw.isRunning());
}

static void test_duration_while_running() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 1000;
  sw.start();
  _stub_millis = 6000; // 5 seconds
  TEST_ASSERT_EQUAL(5, (int)sw.duration());
  _stub_millis = 11000; // 10 seconds
  TEST_ASSERT_EQUAL(10, (int)sw.duration());
}

static void test_stop_from_paused() {
  Stopwatch sw;
  sw.init();
  _stub_millis = 0;
  sw.start();
  _stub_millis = 2000;
  sw.pause();
  TEST_ASSERT(sw.stop());
  TEST_ASSERT(!sw.isRunning());
  TEST_ASSERT(!sw.isPaused());
}

/* ------------------------------------------------------------------ */

int main() {
  printf("=== Stopwatch Tests ===\n");
  RUN_TEST(test_initial_state);
  RUN_TEST(test_start);
  RUN_TEST(test_start_twice_fails);
  RUN_TEST(test_stop);
  RUN_TEST(test_stop_when_stopped_fails);
  RUN_TEST(test_pause);
  RUN_TEST(test_pause_when_stopped_fails);
  RUN_TEST(test_resume_after_pause);
  RUN_TEST(test_reset);
  RUN_TEST(test_resume_with_time);
  RUN_TEST(test_resume_with_zero);
  RUN_TEST(test_duration_while_running);
  RUN_TEST(test_stop_from_paused);
  return test_summary();
}
