# ThemeBuilder
## Build

`build.bat [-d|-r]` (Windows, MSVC, x64/arm64) or `build.sh [-d|-r]` (Linux, g++, x86_64/aarch64), output `../build/theme_builder/`.
Needs cOMS next to this repository (`../cOMS`).

## Tests

`bash tests/run_tests.sh [path to theme_builder]` compares the output for `tests/data` (copies of the GameEditor default theme) byte by byte with `tests/expected`.
The GitHub workflow runs it on Windows + Linux, x64 + arm64, debug + release.
