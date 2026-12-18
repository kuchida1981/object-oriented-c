# Tasks

## 1. Build System & Test Harness Setup

- [x] 1.1 Create root `CMakeLists.txt` (C11, strict warnings, `enable_testing()`) and `.gitignore` (ignoring `build/`), and verify `cmake -S . -B build` configures cleanly
- [x] 1.2 Create the zero-dependency C test harness header `common/include/test_harness.h` (basic assertions, string/memory assertions, `RUN_TEST` runner) and verify it compiles cleanly under `-std=c11 -Wall -Wextra -Wpedantic`

## 2. Partial OOP: `PartialMemStream`

- [x] 2.1 Define the opaque handle API in `partial/include/partial_mem_stream.h` and implement `PartialMemStream` (`create`/`destroy`, internal `init`/`deinit`, dynamic `write`, sequential `read`, `rewind`, `len`, `capacity`, `cstr`, NULL/error guards) in `partial/src/partial_mem_stream.c`, plus `partial/CMakeLists.txt` to build the `partial_oop` library target cleanly
- [x] 2.2 Add unit tests for `PartialMemStream` lifecycle, automatic buffer growth, sequential read/EOF, rewind, and NULL/invalid arguments in `partial/tests/test_partial_oop.c`, register with CTest, and verify `ctest --test-dir build --output-on-failure` passes

## 3. Partial OOP: `PartialLogger` & Demo

- [x] 3.1 Define the opaque handle API in `partial/include/partial_logger.h` and implement `PartialLogger` (composition owning `PartialMemStream`, level filtering `INFO`/`WARN`/`ERROR`, `[PREFIX][LEVEL] message\n` formatting, `contents` retrieval, safe `destroy(NULL)`) in `partial/src/partial_logger.c`
- [x] 3.2 Extend `partial/tests/test_partial_oop.c` with unit tests for `PartialLogger` level filtering, formatting, prefix handling, and lifecycle cleanup, and verify all CTest cases pass without compiler warnings
- [x] 3.3 Create `partial/examples/demo_partial.c`, add it to `partial/CMakeLists.txt`, and verify the compiled demo binary runs and prints expected stream and logger output

## 4. CI Workflow & Roadmap Documentation

- [x] 4.1 Create `.github/workflows/ci.yml` to run CMake configure, build, and `ctest --output-on-failure` on pushes and pull requests to `main`, and verify the YAML syntax and commands match local CMake/CTest invocation
- [x] 4.2 Create root `README.md` documenting project motivation, the 11 OOP concepts mapping (Partial vs Full OOP), Phase 1 build/test/demo commands, and the Phase 1–3 roadmap, and verify the documented commands execute cleanly

## 5. End-to-End Verification

- [x] 5.1 Run a clean build and test pass (`rm -rf build && cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure`) plus run the demo binary, confirming zero warnings and 100% passing tests
