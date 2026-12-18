# Spec Delta

## Purpose

Phase 3 の多言語バインディング（C++・Python・Java・C#）から直接リンクまたは動的ロードして利用できる共有ライブラリ（`ooc_full`）のビルド、シンボルエクスポート規約、および不透明ハンドル完結の C ABI 契約を定義します。

## ADDED Requirements

### Requirement: Shared library build and symbol visibility
The build system SHALL compile the Full OOP module as a shared library (`.so` on Linux, `.dylib` on macOS, `.dll` on Windows) whose public C API functions are explicitly exported with `OOC_API` and wrapped in `extern "C"` guards for C++ compatibility.

#### Scenario: Shared library artifact is produced and symbols are exported
- **WHEN** a developer builds the project with CMake
- **THEN** the `ooc_full` shared library binary is produced in the build output and exports all public stream, formatter, and logger C ABI symbols

### Requirement: FFI-friendly opaque-handle convenience factories
The C ABI SHALL expose factory functions that construct concrete streams as abstract stream handles and construct loggers using an enum formatter selector so foreign-language callers can use the full API using only opaque pointers and primitive types without passing C structs by value.

#### Scenario: Create stream and logger through opaque-pointer-only C ABI
- **WHEN** a caller creates a memory or ring stream as an abstract stream handle, creates a logger using the enum formatter selector (`PLAIN` or `KEY_VALUE`), writes log messages, reads back bytes through the base stream handle, and destroys both handles
- **THEN** every call succeeds using only opaque pointers, integers, and C strings without requiring callers to construct a `OocFormatter` struct by value
