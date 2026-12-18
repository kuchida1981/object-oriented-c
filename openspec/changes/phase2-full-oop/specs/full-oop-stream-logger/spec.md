# Spec Delta

## Purpose

C 言語における全面的オブジェクト指向プログラミング（単一継承・vtable 動的ポリモーフィズム・Fat Pointer インターフェース・コンポジション・C11 `_Generic` 静的ポリモーフィズム）を備えた抽象ストリーム階層、フォーマッタ、およびロガーの公開振る舞いを定義します。

## ADDED Requirements

### Requirement: Polymorphic stream base abstraction with shared statistics
The system SHALL provide an abstract stream handle whose operations (`write`, `read`, `rewind`, `len`, `type_name`, `destroy`) dispatch dynamically at runtime via a virtual function table, while tracking cumulative bytes written and bytes read on the shared base state.

#### Scenario: Operate uniformly on heterogeneous streams through the base handle
- **WHEN** a caller stores memory, ring, and null stream instances as abstract stream pointers in an array and writes the same byte payload to each
- **THEN** each stream executes its own concrete write behavior, reports its concrete type name, updates its base `bytes_written` counter, and is safely released through the base virtual destructor

#### Scenario: Safe NULL handling on abstract stream operations
- **WHEN** a caller invokes stream operations or the virtual destructor with a `NULL` stream handle
- **THEN** the operations return safe error/zero defaults or act as a no-op without dereferencing `NULL`

### Requirement: Single-inheritance concrete stream implementations
The system SHALL implement memory, ring-buffer, and null streams as single-inheritance subclasses of the abstract stream base via first-member struct embedding, each with distinct storage semantics and safe upcasting to the base handle.

#### Scenario: Memory stream grows dynamically and supports C-string inspection
- **WHEN** a caller writes bytes exceeding the initial capacity of a memory stream, rewinds, and reads them back
- **THEN** the memory stream expands automatically, preserves all written bytes in order, and exposes a NUL-terminated string view through its subclass accessor

#### Scenario: Ring buffer stream overwrites oldest bytes on overflow
- **WHEN** a caller creates a ring stream with capacity 8 and writes `"0123456789"` (10 bytes), then reads from the stream
- **THEN** the ring stream retains the latest 8 bytes (`"23456789"`), reports length 8, and records 10 total `bytes_written` on the base statistics

#### Scenario: Null stream discards writes while counting bytes
- **WHEN** a caller writes 12 bytes to a null stream and attempts to read from it
- **THEN** the write succeeds, `len` remains 0, `read` returns 0, and base `bytes_written` equals 12

### Requirement: Fat-pointer formatter interface
The system SHALL define a formatter interface pairing a context pointer with a function-pointer table so callers can swap log formatting strategies (plain and key-value formats) or supply custom implementations without inheriting from a common base struct.

#### Scenario: Swap plain and key-value formatters on the same log event
- **WHEN** a caller formats the same `(WARN, "SYS", "low memory")` event using the plain formatter and then the key-value formatter into separate streams
- **THEN** the plain formatter outputs `"[SYS][WARN] low memory\n"` and the key-value formatter outputs `"level=WARN prefix=SYS msg=\"low memory\"\n"`

### Requirement: Logger composing abstract stream and formatter interface
The system SHALL provide a logger opaque type that composes any abstract stream handle (owned or borrowed) with any formatter interface, filtering messages by minimum log level (`INFO`, `WARN`, `ERROR`).

#### Scenario: Logger writes formatted output into an injected ring stream
- **WHEN** a caller attaches a logger configured with minimum level `WARN` and the key-value formatter to an external ring stream, logs `INFO` and `ERROR` messages, and destroys the logger
- **THEN** only the `ERROR` line is written in key-value format, and destroying a non-owning logger leaves the external stream alive for subsequent reads

#### Scenario: Owning logger destroys its composed stream on destruction
- **WHEN** a caller creates a logger that owns its target stream and destroys the logger
- **THEN** the logger destroys both its formatter context and the owned stream through the virtual destructor without leaking resources

### Requirement: Static polymorphism via C11 _Generic
The system SHALL provide a compile-time polymorphic write macro built with C11 `_Generic` that dispatches `int`, `double`, `const char *`, and `bool` values to typed stream write functions.

#### Scenario: Write heterogeneous scalar and string values via a single generic call
- **WHEN** a caller writes an `int`, a `bool`, a `const char *`, and a `double` into a stream using the `_Generic` write macro
- **THEN** the compiler selects the matching typed write function at compile time and formats each value into the stream in order
