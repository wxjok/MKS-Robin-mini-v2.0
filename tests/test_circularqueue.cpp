/**
 * Unit tests for CircularQueue<T, N> (libs/circularqueue.h)
 */
#include "test_harness.h"

// CircularQueue only depends on <stdint.h> — no mocks needed
#include "../marlin firmware/Marlin-bugfix-2.0.x_RobinMini/Marlin/src/libs/circularqueue.h"

/* ------------------------------------------------------------------ */

static void test_initial_state() {
  CircularQueue<int, 4> q;
  TEST_ASSERT(q.isEmpty());
  TEST_ASSERT(!q.isFull());
  TEST_ASSERT_EQUAL(4, q.size());
  TEST_ASSERT_EQUAL(0, q.count());
}

static void test_enqueue_dequeue_single() {
  CircularQueue<int, 4> q;
  TEST_ASSERT(q.enqueue(42));
  TEST_ASSERT_EQUAL(1, q.count());
  TEST_ASSERT(!q.isEmpty());
  TEST_ASSERT(!q.isFull());

  int val = q.dequeue();
  TEST_ASSERT_EQUAL(42, val);
  TEST_ASSERT(q.isEmpty());
  TEST_ASSERT_EQUAL(0, q.count());
}

static void test_enqueue_until_full() {
  CircularQueue<int, 3> q;
  TEST_ASSERT(q.enqueue(1));
  TEST_ASSERT(q.enqueue(2));
  TEST_ASSERT(q.enqueue(3));
  TEST_ASSERT(q.isFull());
  TEST_ASSERT_EQUAL(3, q.count());

  // Should reject when full
  TEST_ASSERT(!q.enqueue(4));
  TEST_ASSERT_EQUAL(3, q.count());
}

static void test_fifo_ordering() {
  CircularQueue<int, 4> q;
  q.enqueue(10);
  q.enqueue(20);
  q.enqueue(30);

  TEST_ASSERT_EQUAL(10, q.dequeue());
  TEST_ASSERT_EQUAL(20, q.dequeue());
  TEST_ASSERT_EQUAL(30, q.dequeue());
  TEST_ASSERT(q.isEmpty());
}

static void test_wrap_around() {
  CircularQueue<int, 3> q;
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);   // full
  q.dequeue();    // remove 1 → head wraps later
  q.dequeue();    // remove 2

  TEST_ASSERT(q.enqueue(4));
  TEST_ASSERT(q.enqueue(5)); // tail should wrap around

  TEST_ASSERT_EQUAL(3, q.dequeue());
  TEST_ASSERT_EQUAL(4, q.dequeue());
  TEST_ASSERT_EQUAL(5, q.dequeue());
  TEST_ASSERT(q.isEmpty());
}

static void test_peek() {
  CircularQueue<int, 4> q;
  q.enqueue(100);
  q.enqueue(200);

  TEST_ASSERT_EQUAL(100, q.peek());
  TEST_ASSERT_EQUAL(2, q.count());  // peek should not remove
  TEST_ASSERT_EQUAL(100, q.peek());
}

static void test_dequeue_empty_returns_default() {
  CircularQueue<int, 4> q;
  int val = q.dequeue();
  TEST_ASSERT_EQUAL(0, val);  // default-constructed int
  TEST_ASSERT_EQUAL(0, q.count());
}

static void test_mixed_operations() {
  CircularQueue<int, 2> q;
  q.enqueue(1);
  q.enqueue(2);
  TEST_ASSERT(q.isFull());

  TEST_ASSERT_EQUAL(1, q.dequeue());
  TEST_ASSERT(q.enqueue(3));
  TEST_ASSERT_EQUAL(2, q.dequeue());
  TEST_ASSERT_EQUAL(3, q.dequeue());
  TEST_ASSERT(q.isEmpty());
}

static void test_size_one_queue() {
  CircularQueue<int, 1> q;
  TEST_ASSERT(q.isEmpty());
  TEST_ASSERT(q.enqueue(99));
  TEST_ASSERT(q.isFull());
  TEST_ASSERT(!q.enqueue(100));
  TEST_ASSERT_EQUAL(99, q.dequeue());
  TEST_ASSERT(q.isEmpty());
}

/* ------------------------------------------------------------------ */

int main() {
  printf("=== CircularQueue Tests ===\n");
  RUN_TEST(test_initial_state);
  RUN_TEST(test_enqueue_dequeue_single);
  RUN_TEST(test_enqueue_until_full);
  RUN_TEST(test_fifo_ordering);
  RUN_TEST(test_wrap_around);
  RUN_TEST(test_peek);
  RUN_TEST(test_dequeue_empty_returns_default);
  RUN_TEST(test_mixed_operations);
  RUN_TEST(test_size_one_queue);
  return test_summary();
}
