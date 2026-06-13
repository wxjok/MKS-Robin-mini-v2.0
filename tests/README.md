# Host-Side Unit Tests

Standalone unit tests for Marlin library modules that can run on a desktop host without embedded hardware or PlatformIO.

## Modules Covered

| Test file | Module under test | Assertions |
|---|---|---|
| `test_circularqueue.cpp` | `libs/circularqueue.h` | 45 |
| `test_crc16.cpp` | `libs/crc16.h/.cpp` | 9 |
| `test_numtostr.cpp` | `libs/numtostr.h/.cpp` | 36 |
| `test_duration.cpp` | `libs/duration_t.h` | 29 |
| `test_stopwatch.cpp` | `libs/stopwatch.h/.cpp` | 31 |

## Prerequisites

- A C++14-capable compiler (e.g. `g++` 5+, `clang++` 3.4+)
- GNU Make

## Running

```bash
cd tests
make test
```

To rebuild from scratch:

```bash
make clean && make test
```

## Architecture

- **`test_harness.h`** — Lightweight assertion macros and test runner (no external test framework needed).
- **`marlin_stubs.h`** — Minimal stubs for Arduino/Marlin types (`millis()`, `PSTR`, `sprintf_P`, serial macros) so library code compiles on the host.
- Each `test_*.cpp` file is a self-contained test binary with its own `main()`.
