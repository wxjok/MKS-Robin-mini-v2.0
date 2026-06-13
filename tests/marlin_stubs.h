/**
 * Minimal stubs for Arduino / Marlin types and macros so that
 * library source files compile on a desktop host for unit testing.
 */
#pragma once

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>

/* ---- Arduino-compat types ---- */
typedef uint32_t millis_t;
typedef const char* PGM_P;

/* ---- PROGMEM stubs (no-op on host) ---- */
#define PROGMEM
#define PSTR(s) (s)
#define sprintf_P sprintf
#define pgm_read_byte(p) (*(const uint8_t*)(p))

/* ---- Marlin macros ---- */
#define FORCE_INLINE inline
#define _FORCE_INLINE_ inline
#define NOOP (void)0

#define ENABLED(V)  (defined(V##_FLAG) && V##_FLAG)
#define DISABLED(V) (!ENABLED(V))

#define WITHIN(V, L, H) ((V) >= (L) && (V) <= (H))
#define ABS(x)  ((x) < 0 ? -(x) : (x))
#define sq(x)   ((x) * (x))
#define RSQRT(x) (1.0f / sqrtf(x))

#ifndef UNUSED
  #define UNUSED(x) ((void)(x))
#endif

/* millis() stub - returns a controllable fake clock */
extern millis_t _stub_millis;
inline millis_t millis() { return _stub_millis; }

/* Provide a default definition; tests that need it can modify */
millis_t _stub_millis = 0;

/* ---- Marlin serial stubs (no-ops) ---- */
#define SERIAL_ECHOPGM(x)
#define SERIAL_ECHOLNPGM(x)
#define SERIAL_ECHOPAIR_F(s,v,p)
#define SERIAL_ECHOLNPAIR_F(s,v,p)
#define SERIAL_ECHO_F(v,p)
#define SERIAL_EOL()
#define SERIAL_CHAR(c)
#define serialprintPGM(s)
#define DEBUGGING(x) false

/* ---- ui8_to_percent from core/utility.h ---- */
constexpr uint8_t ui8_to_percent(const uint8_t i) { return (int(i) * 100 + 127) / 255; }

/* ---- HAS_PRINT_PROGRESS_PERMYRIAD (disabled for tests) ---- */
/* If you want to test permyriad functions, #define HAS_PRINT_PROGRESS_PERMYRIAD 1 */
