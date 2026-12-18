# Tasks

## 1. Shared Library C ABI & Abstract `OocStream` Base

- [x] 1.1 Create `full/include/ooc_export.h` (`OOC_API`, `OOC_EXTERN_C_BEGIN`/`END`), `full/include/ooc_stream.h` (opaque `OocStream` public API), `full/src/ooc_stream_internal.h` (`struct OocStream` & `OocStreamVTable`), and `full/src/ooc_stream.c` (vtable dispatch, shared `bytes_written`/`bytes_read` tracking, NULL guards), plus `full/CMakeLists.txt` (`ooc_full` SHARED library with hidden default visibility) and `add_subdirectory(full)` in root `CMakeLists.txt`; verify `cmake -S . -B build && cmake --build build` builds `ooc_full` with zero warnings

## 2. Single-Inheritance Concrete Streams

- [x] 2.1 Implement `OocMemStream` (`full/include/ooc_mem_stream.h`, `full/src/ooc_mem_stream.c`) with `OocStream base` as first member, dynamic growth, NUL termination, subclass `cstr`/`as_stream`, and FFI factory `ooc_mem_stream_create_as_stream`; add to `full/CMakeLists.txt` and verify `ooc_full` builds cleanly
- [x] 2.2 Implement `OocRingStream` (`full/include/ooc_ring_stream.h`, `full/src/ooc_ring_stream.c`) with fixed-capacity ring overwrite semantics, rewindable read cursor, and FFI factory `ooc_ring_stream_create_as_stream`, plus `OocNullStream` (`full/include/ooc_null_stream.h`, `full/src/ooc_null_stream.c`) with `/dev/null` sink semantics and FFI factory `ooc_null_stream_create_as_stream`; verify `ooc_full` builds cleanly
- [x] 2.3 Create `full/tests/test_full_oop.c` covering polymorphic `OocStream *` arrays, virtual destructor cleanup, `OocMemStream` dynamic growth, `OocRingStream` wrap-around/overflow/rewind boundaries, `OocNullStream` discard+counting, and NULL guards; register `full_oop_tests` with CTest and verify `ctest --test-dir build --output-on-failure` passes

## 3. Fat-Pointer Interface (`OocFormatter`) & Composed `OocLogger`

- [x] 3.1 Implement `OocFormatter` Fat Pointer interface and built-in `Plain` / `KeyValue` formatters (`full/include/ooc_formatter.h`, `full/src/ooc_formatter.c`) and verify `ooc_full` compiles without warnings
- [x] 3.2 Implement `OocLogger` (`full/include/ooc_logger.h`, `full/src/ooc_logger.c`) composing any `OocStream *` (owned or borrowed) with `OocFormatter`, plus the FFI-friendly enum factory `ooc_logger_create_builtin`, and verify `ooc_full` compiles cleanly
- [x] 3.3 Extend `full/tests/test_full_oop.c` with tests for Plain vs KeyValue formatter swapping, a user-defined custom `OocFormatter` implementation, owned vs borrowed stream lifetimes, level filtering, and FFI opaque-handle-only logger creation; verify all CTest cases pass

## 4. C11 `_Generic` Static Polymorphism & Demo

- [x] 4.1 Implement typed write functions (`ooc_stream_write_i32`, `ooc_stream_write_f64`, `ooc_stream_write_cstr`, `ooc_stream_write_bool`) and the C11 `_Generic` macro `ooc_stream_write_val` (`full/include/ooc_static_poly.h`, `full/src/ooc_static_poly.c`), add static polymorphism unit tests to `full/tests/test_full_oop.c`, and verify CTest passes
- [x] 4.2 Create `full/examples/demo_full.c` showcasing inheritance, vtable dynamic dispatch across all 3 streams, Fat Pointer formatter swapping, logger composition, and `_Generic` writes; add `demo_full` to `full/CMakeLists.txt` and verify the binary executes and prints expected output

## 5. Documentation & End-to-End Verification

- [x] 5.1 Update root `README.md` with Phase 2 implemented status, `full/` directory layout, shared library details, and `demo_full` build/run commands, and verify all documented commands execute cleanly
- [x] 5.2 Run a clean build and test pass (`rm -rf build && cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure --verbose`), run both `demo_partial` and `demo_full`, and inspect exported symbols on the built `ooc_full` shared library (`nm -gU` on macOS / `nm -D` on Linux) confirming zero warnings and exported `ooc_*` C ABI symbols
