# Spec Delta

## MODIFIED Requirements

### Requirement: Strict C11 build and CTest execution
The build system SHALL configure and compile all C libraries (including static Partial OOP and shared Full OOP libraries), unit test executables, and demo binaries using C11 with strict compiler warnings enabled, and MUST register unit tests so they run via CTest.

#### Scenario: Clean CMake configure, build, and test run
- **WHEN** a developer runs CMake configure, CMake build, and CTest against a clean build directory
- **THEN** all Partial OOP and Full OOP targets compile cleanly under C11 without warnings or errors, and all registered unit tests execute and pass

#### Scenario: Zero external C test dependencies
- **WHEN** the unit tests are built in an environment with only a C11 compiler and CMake installed
- **THEN** the test suite builds and runs using only the repository's self-contained C test harness without downloading external packages

### Requirement: Repository roadmap and OOP guide documentation
The repository SHALL document the project purpose, the mapping of all 11 OOP concepts across Partial and Full OOP phases, build/test/demo instructions for implemented phases, and the Phase 1 to Phase 3 roadmap in `README.md`.

#### Scenario: Reader inspects the repository root README
- **WHEN** a reader opens `README.md` at the repository root
- **THEN** they can see the nostalgic OOP-in-C goal, the 11-concept Partial vs Full mapping table, how to build and run both Phase 1 and Phase 2 with CMake/CTest, and the updated status of Phases 1 through 3
