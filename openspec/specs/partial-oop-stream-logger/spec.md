# partial-oop-stream-logger Specification

## Purpose

C 言語における部分的オブジェクト指向プログラミング（不透明ポインタ・コンストラクタ／デストラクタ・メソッド規約・コンポジション）を体現する、可変長メモリストリームおよびロガーの公開振る舞いを定義します。

## Requirements

### Requirement: Opaque memory stream lifecycle management
The system SHALL expose the memory stream type as an opaque handle whose internal representation is hidden from callers, and MUST provide constructor and destructor operations to allocate and release resources safely.

#### Scenario: Create and destroy a memory stream
- **WHEN** a caller creates a memory stream with an initial capacity and later destroys it
- **THEN** the constructor returns a valid non-NULL handle initialized with length 0 and read cursor 0, and the destructor releases all owned memory without error

#### Scenario: Destroying a NULL stream handle
- **WHEN** a caller passes `NULL` to the memory stream destructor
- **THEN** the operation completes safely as a no-op without crashing

#### Scenario: Creating a memory stream with zero initial capacity
- **WHEN** a caller creates a memory stream with an initial capacity of 0
- **THEN** the constructor falls back to a positive default capacity and returns a valid non-NULL handle

### Requirement: Dynamic write and sequential read on memory stream
The system SHALL allow callers to write arbitrary byte sequences into a memory stream with automatic buffer growth, read bytes sequentially from the current cursor, rewind the cursor, and query current length and data.

#### Scenario: Write bytes exceeding initial capacity and read them back
- **WHEN** a caller writes more bytes than the stream's initial capacity, rewinds the cursor, and reads the written bytes
- **THEN** the stream automatically expands its internal buffer, reports the exact total written length, and returns the identical byte sequence in order

#### Scenario: Reading at end of stream
- **WHEN** a caller reads from a memory stream whose read cursor has reached the written length
- **THEN** the read operation returns 0 bytes read and leaves the stream state valid

#### Scenario: Null or invalid arguments on stream operations
- **WHEN** a caller invokes write, read, rewind, or length queries with a `NULL` stream handle (or `NULL` data buffer with non-zero length)
- **THEN** the operation fails safely by returning an error status or 0 without dereferencing `NULL`

### Requirement: Logger composed with an owned memory stream
The system SHALL provide a logger opaque type that composes and owns an internal memory stream, offering level-filtered logging (`INFO`, `WARN`, `ERROR`) and retrieval of accumulated log output without exposing buffer management details.

#### Scenario: Log messages at or above the configured minimum level
- **WHEN** a caller creates a logger with a prefix and minimum level `WARN`, logs one `INFO` message, one `WARN` message, and one `ERROR` message, and retrieves the accumulated log text
- **THEN** the `INFO` message is suppressed and the output contains the formatted `WARN` and `ERROR` lines including the configured prefix and level tag in order

#### Scenario: Destroy logger releases composed stream resources
- **WHEN** a caller destroys a logger handle (or passes `NULL`)
- **THEN** the logger destroys its owned memory stream and releases its own storage safely without leaking memory or crashing
