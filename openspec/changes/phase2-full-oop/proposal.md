# Proposal

## Why

Phase 1 では不透明ポインタ・コンストラクタ／デストラクタ・コンポジションによる「部分的 OOP」を構築しました。Phase 2 では同じ仮想ストリーム／ロガー題材を「全面的 OOP」へ発展させ、C 言語で継承・vtable による動的ポリモーフィズム・Fat Pointer インターフェース・C11 `_Generic` 静的ポリモーフィズムの全 11 要素を素直に体現しつつ、Phase 3（C++ / Python / Java / C#）からそのまま呼び出せる安定した共有ライブラリ C ABI を公開します。

## What Changes

- **全面的 OOP 実装（`full/`）を新設**:
  - **抽象基底クラス＋動的ポリモーフィズム（`OocStream` + `OocStreamVTable`）**: 共通の統計状態（`bytes_written`, `bytes_read`）と仮想関数テーブル（`write`, `read`, `rewind`, `len`, `type_name`, `destroy`）を持つ抽象基底クラスを実装する。
  - **単一継承（構造体先頭埋め込み）**: `OocStream` を先頭メンバに配置する 3 つの具象クラス——可変長メモリバッファ `OocMemStream`、固定長上書きリングバッファ `OocRingStream`、UNIX `/dev/null` 相当の `OocNullStream`——を実装する。
  - **インターフェース設計（Fat Pointer: `OocFormatter`）**: `{void *ctx, const OocFormatterVTable *vtable}` による `OocFormatter` インターフェースと、2 つの具象フォーマッタ（`PlainFormatter` / `KeyValueFormatter`）を実装する。
  - **コンポジション（`OocLogger`）**: 任意の `OocStream *`（所有／非所有を選択可能）と任意の `OocFormatter` を組み合わせたロガーを実装する。
  - **静的ポリモーフィズム（C11 `_Generic`）**: `ooc_stream_write_val(stream, value)` により、`int` / `double` / `const char *` / `bool` をコンパイル時に型別関数へディスパッチする。
- **共有ライブラリ C ABI の公開（`libooc_full.dylib` / `libooc_full.so`）**:
  - `OOC_API` シンボル可視性マクロと `extern "C"` ガードをすべての公開ヘッダに備え、CMake で `SHARED` ライブラリ `ooc_full` を生成する。
  - 他言語 FFI から構造体値渡しを避けて呼び出せる不透明ハンドル完結のファクトリ／ヘルパ API を用意する。
- **テスト・デモ・ドキュメントの拡張**:
  - `full/` のユニットテスト（継承・vtable 多態・仮想デストラクタ・リングバッファ境界・インターフェース差し替え・`_Generic` 静的ディスパッチ・FFI ファクトリ）を CTest に登録し、CI で自動検証する。
  - 実行可能なデモ `demo_full` を追加し、`README.md` の Phase 2 ステータスとビルド・実行手順を更新する。

## Capabilities

### New Capabilities

- `full-oop-stream-logger`: 単一継承・vtable 動的ポリモーフィズム・Fat Pointer インターフェース・コンポジション・C11 `_Generic` 静的ポリモーフィズムを備えた `OocStream` 階層、`OocFormatter` インターフェース、および `OocLogger` の公開振る舞い
- `c-abi-shared-library`: 多言語 FFI から利用可能な共有ライブラリ（`ooc_full`）のビルド、シンボル公開規約（`OOC_API` / `extern "C"`）、および不透明ハンドル完結の ABI 契約

### Modified Capabilities

- `c-build-and-ci`: CMake + CTest のビルド・テスト対象を Phase 1 に限定せず Phase 2 の共有ライブラリ・テスト・デモまで包含するように拡張し、`README.md` の Phase 2 進捗・実行ガイド要件を更新する

## Impact

- **新規作成される主要ファイル群**:
  - `full/CMakeLists.txt`
  - `full/include/`（`ooc_export.h`, `ooc_stream.h`, `ooc_mem_stream.h`, `ooc_ring_stream.h`, `ooc_null_stream.h`, `ooc_formatter.h`, `ooc_logger.h`, `ooc_static_poly.h`）
  - `full/src/`（内部継承ヘッダ `ooc_stream_internal.h` および各 `.c` 実装）
  - `full/tests/test_full_oop.c`、`full/examples/demo_full.c`
- **変更される既存ファイル**:
  - `CMakeLists.txt`（`add_subdirectory(full)` の追加）
  - `README.md`（Phase 2 ステータス・構成図・デモ手順の更新）
- **外部依存**: Phase 1 と同じく C11 コンパイラと CMake のみ。サードパーティライブラリ依存なし。
- **Phase 3 への接続**: 共有ライブラリ `ooc_full` と `full/include/` の公開ヘッダが、そのまま Phase 3 の C++ / Python `ctypes` / Java JNI / C# P/Invoke バインディングのターゲットになる。
