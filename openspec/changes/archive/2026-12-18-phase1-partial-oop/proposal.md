# Proposal

## Why

このリポジトリは、C 言語でクラシックなオブジェクト指向プログラミング（OOP）を素直かつ読みやすく実装し、コードを読み返してノスタルジックな気分に浸ることを目的としています。まずは Phase 1 として、全体のビルド・テスト・CI 基盤と、実務の C でよく見られる「部分的 OOP パターン（ハンドル指向 C）」を仮想ストリーム／ロガー題材で構築し、Phase 2（全面的 OOP）・Phase 3（他言語バインディング）へ段階的に発展させる土台を整えます。

## What Changes

- **CMake + CTest による C11 ビルド＆テスト基盤を新設**:
  - `-std=c11` と厳格な警告フラグ（`-Wall -Wextra -Wpedantic`）でビルドするルート `CMakeLists.txt` を構築する。
  - 外部依存ゼロの軽量自作 C ユニットテストヘッダを追加し、CTest で実行できるようにする。
- **部分的 OOP パターン（`partial/`）の実装**:
  - 仮想ストリーム／ロガー題材で、`MemStream`（可変長メモリバッファストリーム）と `Logger`（`MemStream` をコンポジションで所有するログ出力器）を実装する。
  - クラス相当の `struct`、第 1 引数 `self` 規約のメソッド、不透明ポインタによるカプセル化、抽象化、コンストラクタ（`create`/`init`）・デストラクタ（`destroy`/`deinit`）、コンポジションの 7 要素を素直な C コードで表現する。
  - 部分的 OOP の使い方を示す実行可能な小さなデモプログラムを提供する。
- **GitHub Actions CI の最小構成を追加**:
  - push / pull request ごとに CMake ビルドと CTest を自動実行して品質を検証するワークフローを追加する。
- **全体ロードマップの文書化（`README.md`）**:
  - プロジェクトの目的、11 の OOP 要素と「部分的 OOP vs 全面的 OOP」の対応表、Phase 1〜3 のロードマップ（Phase 2: 継承・vtable・インターフェース・`_Generic` 静的ポリモーフィズム＋共有ライブラリ C ABI、Phase 3: C++/Python `ctypes`/Java JNI/C# P/Invoke バインディング＋全言語 CI）を `README.md` に記録する。

## Capabilities

### New Capabilities

- `partial-oop-stream-logger`: C11 による部分的 OOP パターン（不透明ポインタ・コンストラクタ／デストラクタ・メソッド・コンポジション）で実装された `MemStream` と `Logger` の公開 API および振る舞い
- `c-build-and-ci`: CMake + CTest による C11 ビルド、依存ゼロのユニットテスト実行、および GitHub Actions による自動検証基盤

### Modified Capabilities

<!-- 既存スペックなし -->

## Impact

- **新規作成される主要ファイル群**:
  - `README.md`（プロジェクト概要・11 OOP 要素マッピング・Phase 1〜3 ロードマップ）
  - `CMakeLists.txt` および `partial/` 配下のヘッダ・ソース・テスト・デモ
  - `common/include/test_harness.h`（軽量自作テストヘッダ）
  - `.github/workflows/ci.yml`（CI ワークフロー）
- **外部依存**: C11 コンパイラ（Clang / GCC）と CMake のみ。サードパーティ製 C ライブラリには依存しない。
- **Phase 2 以降への影響**: Phase 1 のディレクトリ構造（`partial/`, `common/`）と CMake 構成は、Phase 2 の `full/`（共有ライブラリ C ABI 含む）と Phase 3 の `bindings/`（C++, Python, Java, C#）を自然に並列追加できる前提で設計する。
