# MarketDataFeedHandler

Minimal C++20/CMake project for an options market data feed handler.

## What this project includes

- CSV parser for option quote messages
- Feed handler with accepted/rejected message accounting
- Publisher interface so output can be swapped (console, file, socket, etc.)
- Console publisher implementation
- Example application that processes a small sample feed
- Basic test executable integrated with CTest

## Message format

The demo parser expects each incoming message in CSV format:

symbol,expiry,strike,optionType,bid,ask,last,timestampNs

Example:

AAPL,2026-06-19,210.0,C,4.1,4.2,4.15,1712751000123456789

## Project layout

- `include/mdfh/` public headers
- `src/` implementation and demo app entrypoint
- `tests/` basic feed handler tests
- `CMakeLists.txt` build definition

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run demo app

```bash
./build/mdfh_app
```

## Run tests

```bash
ctest --test-dir build --output-on-failure
```
