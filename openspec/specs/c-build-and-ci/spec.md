# c-build-and-ci Specification

## Purpose

CMake と CTest による C11 ビルドおよび依存ゼロのユニットテスト実行、さらに GitHub Actions による自動ビルド・テスト検証の振る舞いを定義します。

## Requirements

### Requirement: Strict C11 build and CTest execution
The build system SHALL configure and compile all C libraries, unit test executables, and demo binaries using C11 with strict compiler warnings enabled, and MUST register unit tests so they run via CTest.

#### Scenario: Clean CMake configure, build, and test run
- **WHEN** a developer runs CMake configure, CMake build, and CTest against a clean build directory
- **THEN** all Phase 1 targets compile cleanly under C11 without warnings or errors, and all registered unit tests execute and pass

#### Scenario: Zero external C test dependencies
- **WHEN** the unit tests are built in an environment with only a C11 compiler and CMake installed
- **THEN** the test suite builds and runs using only the repository's self-contained C test harness without downloading external packages

### Requirement: Automated CI verification workflow
The repository SHALL include a GitHub Actions workflow that automatically configures, builds, and runs CTest on pushes and pull requests targeting the default branch.

#### Scenario: CI workflow triggers on push or pull request
- **WHEN** a commit is pushed to the main branch or a pull request is opened against it
- **THEN** the CI workflow builds the project with CMake and executes CTest, failing the check if any build step or unit test fails

### Requirement: Repository roadmap and OOP guide documentation
The repository SHALL document the project purpose, the mapping of all 11 OOP concepts across Partial and Full OOP phases, build/test instructions, and the Phase 1 to Phase 3 roadmap in `README.md`.

#### Scenario: Reader inspects the repository root README
- **WHEN** a reader opens `README.md` at the repository root
- **THEN** they can see the nostalgic OOP-in-C goal, the 11-concept Partial vs Full mapping table, how to build and run Phase 1 with CMake/CTest, and the planned scope of Phase 2 and Phase 3
