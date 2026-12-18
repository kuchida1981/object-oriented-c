# object-oriented-c

C 言語でクラシックなオブジェクト指向プログラミング（OOP）を素直かつ読みやすく実装し、コードを読み返してノスタルジックな気分に浸るためのリポジトリです。

重厚なマクロ黒魔術ではなく、**UNIX / POSIX 文化の `FILE*` や VFS を思わせる「仮想ストリーム／ロガー」**を題材に、実務の C でよく書かれる **部分的 OOP（ハンドル指向 C）** から、継承・vtable・インターフェース・`_Generic` まで備えた **全面的 OOP**、さらにその C ABI を **C++ / Python / Java / C#** から呼び出すところまで段階的に育てていきます。

---

## 11 の OOP 要素マッピング

同じ「仮想ストリーム／ロガー」題材を、**Part 1: 部分的 OOP (`partial/`)** と **Part 2: 全面的 OOP (`full/`)** で対比します。

| OOP 要素 | Part 1: 部分的 OOP (`partial/`) | Part 2: 全面的 OOP (`full/`) |
| :--- | :--- | :--- |
| クラス相当 (`struct`) | `PartialMemStream`, `PartialLogger` | `OocStream`, `OocMemStream`, `OocRingStream`, `OocNullStream`, `OocLogger` |
| メソッド | 第 1 引数に `self`（参照のみは `const`）を取る関数規約 | 同左（基底・派生それぞれに定義） |
| カプセル化 | ヘッダ前方宣言＋不透明ポインタ（`.c` に実体隠蔽） | 公開 ABI は不透明ポインタ、継承用レイアウトは内部ヘッダ (`ooc_stream_internal.h`) に分離 |
| 抽象化 | 動的バッファ管理を隠蔽した読み書き・ログ API | 具象実装を知らずに抽象 `OocStream` 経由で操作 |
| コンストラクタ | `*_create()` + 内部 `*_init()` の 2 段初期化 | 派生コンストラクタから基底 `ooc_stream_init()` を呼び出し |
| デストラクタ | `*_destroy()` + 内部 `*_deinit()`（`NULL` 安全） | 仮想デストラクタ `ooc_stream_destroy()` 経由で安全に解放 |
| コンポジション | `PartialLogger` が `PartialMemStream` を所有 | `OocLogger` が任意の `OocStream*`（所有／借用）と `OocFormatter` を組み合わせる |
| 継承 | --（使わない） | 基底 `OocStream` を先頭メンバに埋め込む単一継承（C11 6.7.2.1p15） |
| 動的ポリモーフィズム | --（使わない） | `OocStreamVTable`（関数ポインタテーブル）による実行時ディスパッチ |
| インターフェース | --（使わない） | `OocFormatter`（`{void *ctx, const OocFormatterVTable *vtable}` の Fat Pointer 設計） |
| 静的ポリモーフィズム | --（使わない） | C11 `_Generic` による `ooc_stream_write_val(s, int/double/bool/str)` |

---

## ビルド・テスト・デモ実行

必要なツールは **C11 コンパイラ（Clang / GCC）** と **CMake（3.16+）** のみです。外部テストフレームワークへの依存はありません。

```bash
# Configure & Build (static partial_oop + shared ooc_full + tests + demos)
cmake -S . -B build
cmake --build build

# Run all unit tests via CTest (partial_oop_tests & full_oop_tests)
ctest --test-dir build --output-on-failure --verbose

# Run Phase 1 (Partial OOP) demo
./build/partial/demo_partial

# Run Phase 2 (Full OOP) demo
./build/full/demo_full
```

ビルドすると、`build/full/libooc_full.dylib`（macOS）または `build/full/libooc_full.so`（Linux）が生成されます。公開シンボルは `OOC_API`＋`extern "C"` で明示的にエクスポートされ、デフォルト可視性は `hidden` になっています。

---

## ディレクトリ構成（現在）

```text
object-oriented-c/
├── CMakeLists.txt
├── README.md
├── .github/workflows/ci.yml
├── common/
│   └── include/test_harness.h          # 依存ゼロの軽量自作 C11 テストハーネス
├── partial/                            # Phase 1: 部分的 OOP (static library)
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── partial_mem_stream.h        # 不透明ハンドル・メソッド規約
│   │   └── partial_logger.h            # 抽象化・コンポジション
│   ├── src/
│   │   ├── partial_mem_stream.c        # 構造体隠蔽・2段 ctor/dtor・動的拡張
│   │   └── partial_logger.c            # PartialMemStream 所有・レベルフィルタ
│   ├── tests/test_partial_oop.c        # CTest 登録ユニットテスト (8 cases)
│   └── examples/demo_partial.c         # 実行可能なデモ
└── full/                               # Phase 2: 全面的 OOP (shared library C ABI)
    ├── CMakeLists.txt
    ├── include/
    │   ├── ooc_export.h                # OOC_API 可視性マクロ & extern "C" ガード
    │   ├── ooc_stream.h                # 抽象基底 OocStream 公開 API (不透明)
    │   ├── ooc_mem_stream.h            # 派生 OocMemStream + FFI ファクトリ
    │   ├── ooc_ring_stream.h           # 派生 OocRingStream + FFI ファクトリ
    │   ├── ooc_null_stream.h           # 派生 OocNullStream + FFI ファクトリ
    │   ├── ooc_formatter.h             # Fat Pointer インターフェース OocFormatter
    │   ├── ooc_logger.h                # コンポジション OocLogger + FFI Enum ファクトリ
    │   └── ooc_static_poly.h           # C11 _Generic 静的ポリモーフィズム
    ├── src/
    │   ├── ooc_stream_internal.h       # 継承用内部レイアウト (struct OocStream / VTable)
    │   ├── ooc_stream.c
    │   ├── ooc_mem_stream.c
    │   ├── ooc_ring_stream.c
    │   ├── ooc_null_stream.c
    │   ├── ooc_formatter.c
    │   ├── ooc_logger.c
    │   └── ooc_static_poly.c
    ├── tests/test_full_oop.c           # CTest 登録ユニットテスト (10 cases)
    └── examples/demo_full.c            # 実行可能なデモ
```

---

## ロードマップ

- **Phase 1: 基盤 & 部分的 OOP (`partial/`)** — *Implemented*
  - CMake + CTest による C11 厳格ビルドと依存ゼロの自作テストハーネス
  - 部分的 OOP 版 `PartialMemStream` / `PartialLogger`（7 要素）とユニットテスト・デモ
  - GitHub Actions CI（GCC / Clang マトリクスで自動ビルド＆テスト）
- **Phase 2: 全面的 OOP (`full/`) & 共有ライブラリ C ABI** — *Implemented*
  - 単一継承（構造体先頭埋め込み）＋ `OocStreamVTable` による動的ポリモーフィズム（`OocMemStream`, `OocRingStream`, `OocNullStream`）
  - Fat Pointer によるインターフェース設計（`OocFormatter`：`Plain` / `KeyValue` / ユーザーカスタム）
  - 任意の `OocStream*` と `OocFormatter` を組み合わせる `OocLogger`
  - C11 `_Generic` による静的ポリモーフィズム（`ooc_stream_write_val`）
  - 他言語から呼び出し可能な共有ライブラリ（`libooc_full.so` / `.dylib`）と不透明ハンドル完結の C ABI 公開
- **Phase 3: 他言語バインディング (`bindings/`) & マルチ言語 CI** — *Planned*
  - **C++**: `extern "C"` 直接リンク＋RAII ラッパークラス
  - **Python**: 標準ライブラリ `ctypes`
  - **Java**: JNI（Java Native Interface）
  - **C#**: P/Invoke（`[DllImport]` + `SafeHandle`）
  - GitHub Actions CI を 4 言語すべての自動テスト検証へ拡張
