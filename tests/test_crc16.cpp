/**
 * Unit tests for crc16() (libs/crc16.h / crc16.cpp)
 */
#include "test_harness.h"

// crc16 only depends on <stdint.h>
#include "../marlin firmware/Marlin-bugfix-2.0.x_RobinMini/Marlin/src/libs/crc16.h"

// Pull in the implementation directly (single translation unit)
#include "../marlin firmware/Marlin-bugfix-2.0.x_RobinMini/Marlin/src/libs/crc16.cpp"

/* ------------------------------------------------------------------ */

static void test_crc16_empty() {
  uint16_t crc = 0;
  crc16(&crc, nullptr, 0);
  TEST_ASSERT_EQUAL_HEX(0x0000, crc);
}

static void test_crc16_single_byte() {
  uint16_t crc = 0;
  uint8_t data = 0x31; // '1'
  crc16(&crc, &data, 1);
  // CCITT CRC-16 of single byte 0x31 starting from 0
  TEST_ASSERT(crc != 0); // non-trivial result
}

static void test_crc16_known_vector_A() {
  // Compute CRC-16/XMODEM for "A" (0x41)
  uint16_t crc = 0;
  uint8_t data = 'A';
  crc16(&crc, &data, 1);
  // CRC-16/XMODEM("A") = 0x58E5 (poly 0x1021, init 0)
  TEST_ASSERT_EQUAL_HEX(0x58E5, crc);
}

static void test_crc16_known_vector_123456789() {
  // CRC-16/XMODEM of "123456789" = 0x31C3
  uint16_t crc = 0;
  const char *data = "123456789";
  crc16(&crc, data, 9);
  TEST_ASSERT_EQUAL_HEX(0x31C3, crc);
}

static void test_crc16_incremental() {
  // Feeding data in chunks should produce the same CRC
  uint16_t crc_full = 0;
  const char *data = "Hello, Marlin!";
  uint16_t len = (uint16_t)strlen(data);
  crc16(&crc_full, data, len);

  uint16_t crc_inc = 0;
  crc16(&crc_inc, data, 5);       // "Hello"
  crc16(&crc_inc, data + 5, len - 5); // ", Marlin!"

  TEST_ASSERT_EQUAL_HEX(crc_full, crc_inc);
}

static void test_crc16_different_data_different_crc() {
  uint16_t crc1 = 0, crc2 = 0;
  uint8_t data1[] = { 0x00 };
  uint8_t data2[] = { 0xFF };
  crc16(&crc1, data1, 1);
  crc16(&crc2, data2, 1);
  TEST_ASSERT(crc1 != crc2);
}

static void test_crc16_all_zeros() {
  uint16_t crc = 0;
  uint8_t data[4] = { 0, 0, 0, 0 };
  crc16(&crc, data, 4);
  TEST_ASSERT_EQUAL_HEX(0x0000, crc);
}

static void test_crc16_all_ones() {
  uint16_t crc = 0;
  uint8_t data[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
  crc16(&crc, data, 4);
  TEST_ASSERT(crc != 0);
}

static void test_crc16_nonzero_initial() {
  // Verify that a non-zero initial CRC value produces a different result
  uint16_t crc1 = 0, crc2 = 0xFFFF;
  uint8_t data[] = { 0x01, 0x02, 0x03 };
  crc16(&crc1, data, 3);
  crc16(&crc2, data, 3);
  TEST_ASSERT(crc1 != crc2);
}

/* ------------------------------------------------------------------ */

int main() {
  printf("=== CRC16 Tests ===\n");
  RUN_TEST(test_crc16_empty);
  RUN_TEST(test_crc16_single_byte);
  RUN_TEST(test_crc16_known_vector_A);
  RUN_TEST(test_crc16_known_vector_123456789);
  RUN_TEST(test_crc16_incremental);
  RUN_TEST(test_crc16_different_data_different_crc);
  RUN_TEST(test_crc16_all_zeros);
  RUN_TEST(test_crc16_all_ones);
  RUN_TEST(test_crc16_nonzero_initial);
  return test_summary();
}
