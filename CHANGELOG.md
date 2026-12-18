# Changelog

Notable project changes are recorded here. Entries remain under `Unreleased`
until included in a versioned release.

## [Unreleased]

### Changed

- Standardize the Windows build, automated tests, installation, and CI.
- Register the non-interactive unit suite with CTest.
- Use the PolyForm Noncommercial License 1.0.0 consistently.
- Add explicit `arm64`, `x64`, and `x86` build architecture selection.
- Add native ARM64 build, ZIP packaging, and CMake package installation support.
- Add an interactive toast confirmation test and English output for manual toast tests.
- Organize tests by purpose and use CMake's standard `BUILD_TESTING` option.
- Verify the installed package with a standalone consumer and export the C++20
  requirement to downstream targets.
- Skip execution of cross-architecture tests while still building and
  packaging those targets.
- Link the Windows property system through the library target for shortcut creation.
- Remove unused duplicate v2 types and the unbuilt legacy integration test suite.

## [0.9.0]

### Added

- C++20 toast notifications using Windows Runtime APIs, with text, images,
  progress, buttons, inputs, and notification history.
- Helpers for AppID registration and shortcut creation.
- Unit tests, interactive examples, and an installable CMake target.
