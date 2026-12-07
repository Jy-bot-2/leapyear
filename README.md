# leapyear

A deliberately small C project used to exercise a real build pipeline on GitHub
Actions: CMake configure, compile with `-Wall -Wextra -Wpedantic -Werror`,
run the CTest suite, smoke-test the CLI, and upload the binary.

## Layout

```
include/leap.h        public API
src/leap.c            leap-year and day-of-year logic
src/main.c            small CLI
tests/test_leap.c     table-driven CTest binary
.github/workflows/build.yml
```

## Build and test locally

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/leap_cli 2024
./build/leap_cli 2024 2 29     # day 60 of 2024
./build/leap_cli 1900 2 29     # rejected
```

## Rules implemented

- A year is a leap year when divisible by 4, except century years, which are
  leap only when divisible by 400.
- `leap_day_of_year` returns 0 for impossible dates (Feb 30, Apr 31, month 13).

## CI

`build.yml` runs a `Debug`/`Release` matrix on every push to `main`, every pull
request, and on manual dispatch. Each matrix leg must pass configure, build,
test, and the smoke run; failing any of them fails the job.
