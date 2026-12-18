# Design

## Context

リポジトリは初期化直後（`openspec/` のみ）の状態です（動機・背景は `proposal.md` を参照）。ローカル開発環境（macOS / Apple Clang / CMake 4.x）および CI（Linux / GitHub Actions）の両方で追加パッケージなしにビルド・検証でき、Phase 2（全面的 OOP・共有ライブラリ C ABI）と Phase 3（C++/Python/Java/C# バインディング）を無理なく並列追加できる土台を Phase 1 で整えます。

## Goals / Non-Goals

**Goals:**
- C11 の標準機能だけで、読みやすくクラシックな「部分的 OOP（ハンドル指向 C）」の模範実装を `partial/` に構築する。
- CMake + CTest と依存ゼロの軽量テストハーネスにより、コマンド一発でビルドとテストを検証できるようにする。
- GitHub Actions で継続的にビルドとテストを検証する最小 CI を整備する。
- Phase 1〜3 の全体ロードマップと 11 の OOP 要素マッピングを `README.md` に定着させる。

**Non-Goals:**
- 継承、vtable による動的ポリモーフィズム、インターフェース（Fat Pointer）、`_Generic` 静的ポリモーフィズム（Phase 2 のスコープ）。
- 共有ライブラリ（`.so` / `.dylib`）としての C ABI エクスポート（Phase 2 のスコープ）。
- C++ / Python / Java / C# からの FFI 利用例とマルチ言語 CI（Phase 3 のスコープ）。
- 複雑なプリプロセッサマクロによる擬似 OOP フレームワーク化。

## Decisions

### 1. 将来フェーズを見据えたディレクトリ構成

Phase 2・3 を既存構造を壊さず並列追加できるよう、以下のレイアウトを採用する。

```text
object-oriented-c/
├── CMakeLists.txt
├── README.md
├── .github/
│   └── workflows/
│       └── ci.yml
├── common/
│   └── include/
│       └── test_harness.h
└── partial/
    ├── CMakeLists.txt
    ├── include/
    │   ├── partial_mem_stream.h
    │   └── partial_logger.h
    ├── src/
    │   ├── partial_mem_stream.c
    │   └── partial_logger.c
    ├── tests/
    │   └── test_partial_oop.c
    └── examples/
        └── demo_partial.c
```

- **理由**: Phase 2 では `full/`、Phase 3 では `bindings/{cpp,python,java,csharp}/` をルート並列に足すだけで済み、ルート `CMakeLists.txt` の `add_subdirectory()` で段階的に統合できる。
- **代替案**: ルート直下に `src/` と `include/` を置くフラット構成。部分的 OOP と全面的 OOP を並べて見比べる目的に対して境界が曖昧になるため不採用。

### 2. 不透明ポインタ・名前空間プレフィックス・2 段ライフサイクル規約

C におけるカプセル化とメソッド表現をクラシックかつ明快に示すため、以下の規約を採用する。

- **名前空間プレフィックス**: すべての公開型・関数に `Partial*` / `partial_*` を付与する（C における名前空間規約そのものであり、Phase 2 の型名との衝突も防ぐ）。
- **不透明ポインタ（カプセル化）**: 公開ヘッダでは `typedef struct PartialMemStream PartialMemStream;` の前方宣言のみを公開し、構造体定義は `.c` ファイル内部に隠蔽する。
- **メソッド規約**: すべてのメソッド関数は第 1 引数に `self`（参照のみのメソッドは `const Partial* *self`）を取る。
- **コンストラクタ／デストラクタ**:
  - 公開 API: `partial_mem_stream_create(size_t initial_capacity)` / `partial_mem_stream_destroy(PartialMemStream *self)`
  - 内部ヘルパ: `.c` 内に `static` な `*_init` / `*_deinit` を分離し、「メモリ確保と初期化の分離」という C の定番イディオムを読み取れるようにする。
  - `destroy(NULL)` は `free(NULL)` に倣い安全な no-op とする。
- **代替案**: ヘッダに構造体定義を公開しスタック確保を許可する方式。呼び出し側が内部フィールドに直接触れてしまい、カプセル化の意図が弱まるため不採用。

### 3. `PartialMemStream` と `PartialLogger` の API とコンポジション設計

- **`PartialMemStream`**:
  - 内部で動的バイト配列 (`data`, `len`, `cap`, `read_pos`) を管理し、書き込み時に容量不足なら自動拡張（倍増ベース）する。
  - 内部バッファは常に `len` バイトの直後に NUL 終端 `'\0'` を維持し（実確保量は `cap + 1`）、バイナリ読み書き (`write` / `read` / `rewind` / `len` / `capacity`) に加えて `partial_mem_stream_cstr()` で安全に読み取り専用 C 文字列参照を得られるようにする。
- **`PartialLogger`**:
  - `typedef enum { PARTIAL_LOG_INFO = 0, PARTIAL_LOG_WARN, PARTIAL_LOG_ERROR } PartialLogLevel;`
  - 内部構造体が `PartialMemStream *stream`、`PartialLogLevel min_level`、`char *prefix` を所有する（コンポジション）。
  - `partial_logger_create(const char *prefix, PartialLogLevel min_level)` で内部ストリームも生成し、`partial_logger_destroy()` で内部ストリームごと解放する。
  - `partial_logger_log` / `partial_logger_info` / `partial_logger_warn` / `partial_logger_error` で `[PREFIX][LEVEL] message\n` 形式のログを出力し、`partial_logger_contents(const PartialLogger *self)` で蓄積済みログを参照できるようにする。

### 4. CMake + CTest と厳格な C11 設定

- ルート `CMakeLists.txt` で `cmake_minimum_required(VERSION 3.16)`、C11 必須 (`CMAKE_C_STANDARD 11`, `CMAKE_C_STANDARD_REQUIRED ON`, `CMAKE_C_EXTENSIONS OFF`) を設定する。
- ターゲットごとに警告オプションを付与する（GCC / Clang: `-Wall -Wextra -Wpedantic`、MSVC: `/W4`）。
- `enable_testing()` を有効化し、`partial` のユニットテスト実行ファイルを `add_test()` で登録する。
- **代替案**: 単一 `Makefile`。シンプルだが macOS / Linux の共有ライブラリ差異や将来の C++・JNI 検出を見据え、CMake を採用する。

### 5. 依存ゼロの軽量自作 C テストハーネス

- `common/include/test_harness.h` に最小限のマクロ（`TEST_ASSERT`, `TEST_ASSERT_EQ_INT`, `TEST_ASSERT_EQ_SIZE`, `TEST_ASSERT_STR_EQ`, `TEST_ASSERT_MEM_EQ`, `RUN_TEST` 等）をヘッダオンリーで実装する。
- **理由**: 外部テストフレームワーク（Unity / Criterion / Check 等）の取得・管理を不要にし、オフラインかつ最速でビルド・実行でき、C 言語の素朴な雰囲気とも調和する。

### 6. GitHub Actions CI と `README.md` ロードマップ

- `.github/workflows/ci.yml` で `ubuntu-latest` 上での `cmake -S . -B build` → `cmake --build build` → `ctest --test-dir build --output-on-failure` を `push` / `pull_request` で実行する。
- `README.md` に、目的・11 OOP 要素の Partial/Full 対照表・Phase 1 ビルド／テスト／デモ手順・Phase 1〜3 ロードマップをまとめる。Phase 2・3 の OpenSpec change は各フェーズ開始時に切る運用とする。

## Risks / Trade-offs

- **動的バッファ拡張時の `size_t` オーバーフローや `realloc` 失敗時のメモリリーク** → 容量計算前に上限チェックを行い、`realloc` の戻り値を一時ポインタで受けて失敗時は既存バッファを壊さずエラー返却する。
- **テストハーネスの機能制限** → Phase 1〜2 の単体テストでは基本アサーション＋失敗行番号出力で十分であり、必要になった時点で `common/include/test_harness.h` を小さく拡張する。
- **macOS ローカル環境と Linux CI 環境のコンパイラ差異（Apple Clang vs GCC）** → C11 準拠（`CMAKE_C_EXTENSIONS OFF`）と `-Wall -Wextra -Wpedantic` を徹底し、POSIX 固有拡張に頼らず標準 C ライブラリ（`stdlib.h`, `string.h`, `stdio.h`, `stdbool.h`, `stddef.h`）のみで実装する。
