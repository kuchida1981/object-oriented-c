# Design

## Context

Phase 1 で構築した CMake + CTest 基盤、依存ゼロテストハーネス (`common/include/test_harness.h`)、および部分的 OOP (`partial/`) が `main` にマージ・アーカイブ済みです（動機は `proposal.md` を参照）。Phase 2 では同じ仮想ストリーム／ロガー題材を「全面的 OOP (`full/`)」として実装し、Phase 3（C++ / Python / Java / C# バインディング）の土台となる共有ライブラリ `ooc_full` を公開します。

## Goals / Non-Goals

**Goals:**
- 単一継承（構造体先頭埋め込み）・vtable 動的ポリモーフィズム・Fat Pointer インターフェース・コンポジション・C11 `_Generic` 静的ポリモーフィズムを、`partial/` と対比しながら読んで楽しめる素直な C11 で実装する。
- 共有ライブラリ（`.so` / `.dylib` / `.dll`）と明示的なシンボルエクスポート（`OOC_API` + `extern "C"`）により、Phase 3 の 4 言語 FFI が構造体値渡しなしで使える安定した C ABI を提供する。
- 既存の `partial/` や CI ワークフローを壊さず、CMake + CTest で自動的にビルド・検証されるようにする。

**Non-Goals:**
- 多重継承、RTTI／動的ダウンキャスト機構、参照カウント GC などの重厚なランタイム基盤。
- C++ / Python / Java / C# のバインディング実装およびマルチ言語 CI 拡張（Phase 3 のスコープ）。
- 複雑なプリプロセッサマクロによる擬似クラス宣言 DSL。

## Decisions

### 1. ディレクトリ構成と `ooc_` 名前空間

`partial/` と並列に `full/` を配置し、公開シンボルは `Ooc*` / `ooc_*` プレフィックスで統一する。

```text
full/
├── CMakeLists.txt
├── include/
│   ├── ooc_export.h            # OOC_API 可視性マクロ & extern "C" ガード
│   ├── ooc_stream.h            # 抽象基底 OocStream の公開 API (不透明)
│   ├── ooc_mem_stream.h        # 派生 OocMemStream + FFI ファクトリ
│   ├── ooc_ring_stream.h       # 派生 OocRingStream + FFI ファクトリ
│   ├── ooc_null_stream.h       # 派生 OocNullStream + FFI ファクトリ
│   ├── ooc_formatter.h         # Fat Pointer インターフェース OocFormatter
│   ├── ooc_logger.h            # コンポジション OocLogger + FFI Enum ファクトリ
│   └── ooc_static_poly.h       # C11 _Generic 静的ポリモーフィズム
├── src/
│   ├── ooc_stream_internal.h   # struct OocStream / OocStreamVTable (継承用内部ヘッダ)
│   ├── ooc_stream.c
│   ├── ooc_mem_stream.c
│   ├── ooc_ring_stream.c
│   ├── ooc_null_stream.c
│   ├── ooc_formatter.c
│   ├── ooc_logger.c
│   └── ooc_static_poly.c
├── tests/
│   └── test_full_oop.c
└── examples/
    └── demo_full.c
```

### 2. カプセル化と単一継承の両立（内部ヘッダによる `protected` 相当）

- 公開ヘッダ `ooc_stream.h` では `typedef struct OocStream OocStream;` の不透明宣言のみを公開する。
- 基底構造体 `struct OocStream { const OocStreamVTable *vtable; size_t bytes_written; size_t bytes_read; };` と仮想関数テーブル `OocStreamVTable` は `full/src/ooc_stream_internal.h` に閉じ込め、派生クラス実装 `.c` だけが参照する（C++ の `protected` 相当）。
- 派生構造体（`OocMemStream`, `OocRingStream`, `OocNullStream`）は `OocStream base;` を**先頭メンバ**に配置する。C11 規格 §6.7.2.1p15 により構造体ポインタと先頭メンバポインタの相互変換が保証されるため、安全なアップキャスト (`&self->base`) と派生メソッド内でのダウンキャスト (`(OocMemStream *)base`) が実現できる。
- 基底の `ooc_stream_write` / `ooc_stream_read` が vtable ディスパッチと同時に `bytes_written` / `bytes_read` を更新し、共通状態と仮想ディスパッチの組み合わせを明快に示す。
- **代替案**: `struct OocStream` を公開ヘッダに出して外部からの継承を可能にする案。公開 ABI に構造体レイアウトが固定化されカプセル化が弱まるため不採用（外部拡張性はインターフェース側 `OocFormatter` で示す）。

### 3. 3 つの具象ストリームの役割分担

- **`OocMemStream`**: Phase 1 の `PartialMemStream` と同じ動的拡張メモリバッファ＋NUL 終端維持。派生固有メソッド `ooc_mem_stream_cstr()` と `ooc_mem_stream_as_stream()` を持つ。
- **`OocRingStream`**: 固定長 `cap` バイトの循環バッファ（`head`, `count`, `read_offset`）。書き込みが `cap` を超えると最古のバイトを上書きし、常に最新 `cap` バイトを保持する。上書き発生時は `read_offset` を上書きバイト数分だけ戻して（最小 0）破棄済み領域を指さないようにし、`rewind()` で保持中の先頭から再読み取りできる。初期 `cap == 0` はデフォルト 64 バイトへフォールバック。
- **`OocNullStream`**: UNIX `/dev/null` 相当。`write` は常に成功してデータを破棄、`read` と `len` は常に `0` だが、基底の `bytes_written` 統計は正確にカウントされる。

### 4. Fat Pointer インターフェース (`OocFormatter`) と FFI 向け Enum ファクトリ

- `OocFormatter` は `{ void *ctx; const OocFormatterVTable *vtable; }` の値型 Fat Pointer として設計し、継承階層に属さず任意の型がフォーマット契約を実装できるようにする。
  - 組み込み 2 種: `ooc_formatter_plain()`（`[PREFIX][LEVEL] message\n`）と `ooc_formatter_kv()`（`level=WARN prefix=SYS msg="message"\n`）。どちらも状態を持たないため `ctx = NULL`, `destroy = NULL` で安全に使える。
  - `OocLogger` は `ooc_logger_create(OocStream *stream, bool owns_stream, const char *prefix, OocLogLevel min_level, OocFormatter formatter)` で任意の `OocStream *` と任意の `OocFormatter`（カスタム実装含む）を組み合わせられる。
- Phase 3 の FFI 呼び出しを簡単にするため、構造体値渡しを不要にする便利ファクトリも公開する：
  - `ooc_mem_stream_create_as_stream(size_t initial_capacity)` / `ooc_ring_stream_create_as_stream(size_t capacity)` / `ooc_null_stream_create_as_stream(void)`
  - `ooc_logger_create_builtin(OocStream *stream, bool owns_stream, const char *prefix, OocLogLevel min_level, OocFormatterKind kind)`

### 5. C11 `_Generic` による静的ポリモーフィズム (`ooc_static_poly.h`)

- 型別エクスポート関数を用意する：
  - `ooc_stream_write_i32(OocStream *self, int value)`
  - `ooc_stream_write_f64(OocStream *self, double value)`（`%.2f` 等の決定的な表現）
  - `ooc_stream_write_cstr(OocStream *self, const char *value)`
  - `ooc_stream_write_bool(OocStream *self, bool value)`（`"true"` / `"false"`）
- C11 呼び出し側向けに `#if !defined(__cplusplus)` ガード付きで `_Generic` マクロ `ooc_stream_write_val(stream, val)` を定義する。C の文字列リテラルは `char *` へ減衰するため、`char *` と `const char *` の両方を `ooc_stream_write_cstr` に割り当て、`_Bool` を `ooc_stream_write_bool`、`int` を `ooc_stream_write_i32`、`double` を `ooc_stream_write_f64` に割り当てる。

### 6. 共有ライブラリビルドとシンボル可視性

- `full/CMakeLists.txt` で `add_library(ooc_full SHARED ...)` を定義し、`C_VISIBILITY_PRESET hidden` と `OOC_FULL_BUILDING` マクロを設定する。
- `ooc_export.h` で `OOC_API` を定義（GCC/Clang: `__attribute__((visibility("default")))`、MSVC: `dllexport` / `dllimport`）し、公開関数のみをエクスポートする。
- すべての公開ヘッダを `OOC_EXTERN_C_BEGIN` / `OOC_EXTERN_C_END` で囲み、Phase 3 の C++ からそのまま `#include` できるようにする。
- ルート `CMakeLists.txt` に `add_subdirectory(full)` を追加する。既存 CI（`.github/workflows/ci.yml`）はルート CMake + CTest を実行するため、追加のワークフロー変更なしで GCC / Clang 両環境で自動検証される。

## Risks / Trade-offs

- **C11 `_Generic` と C の型昇格・文字列リテラル型 (`char *` vs `const char *`)** → `_Generic` 選択式に `char *` と `const char *` の両方を明示し、`bool` (`_Bool`), `int`, `double` それぞれをユニットテストで検証する。
- **リングバッファの上書きと読み取りカーソルの整合性** → 書き込み長が `cap` 以上の場合（末尾 `cap` バイトのみ残す）と部分上書きの場合の 2 ケースを明確に分け、境界値テストで検証する。
- **`OocLogger` の `owns_stream` 誤用による二重解放** → `owns_stream == true` のときのみ `ooc_logger_destroy` が `ooc_stream_destroy(self->stream)` を呼び、`false` のときは呼び出し側が責任を持つ契約をヘッダコメントとテストで明示する。
- **`double` フォーマットのロケール／プラットフォーム差** → `snprintf(..., "%.2f", value)` を使い、テストでは標準 `"C"` ロケール下の決定的な値（例：`3.25`）を検証する。
