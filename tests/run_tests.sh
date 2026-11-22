#!/bin/bash
# Tests of theme_builder (Linux + Windows, on Windows from Git Bash / the bash of the CI)
#
# Usage: tests/run_tests.sh [path to theme_builder]
#     default: ../build/theme_builder/theme_builder(.exe), build it first with build.sh / build.bat
#
# Test data (tests/data, copies of GameEditor/assets/themes/default):
#     general.themetxt -> .themebin, hud.layouttxt -> .layoutbin, compared byte by byte with tests/expected
#
# The exit code is the number of failed tests
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
DATA="$SCRIPT_DIR/data"
EXPECTED="$SCRIPT_DIR/expected"

BIN="$1"
if [ -z "$BIN" ]; then
    BIN="$SCRIPT_DIR/../../build/theme_builder/theme_builder"
    [ -f "$BIN.exe" ] && BIN="$BIN.exe"
fi

if [ ! -f "$BIN" ]; then
    echo "theme_builder not found: $BIN (build it first: build.sh / build.bat)"
    exit 1
fi

OUT="$(mktemp -d)"
trap 'rm -rf "$OUT"' EXIT

PASSED=0
FAILED=0
pass() { PASSED=$((PASSED + 1)); echo "  ok    $1"; }
fail() { FAILED=$((FAILED + 1)); echo "  FAIL  $1"; [ -n "$2" ] && sed 's/^/        /' "$2" | head -20; }
run_ok() { local name="$1"; shift; if "$BIN" "$@" > "$OUT/log" 2>&1; then pass "$name"; else fail "$name (exit code $?)" "$OUT/log"; fi; }
same() { if cmp "$2" "$3" > "$OUT/diff" 2>&1; then pass "$1"; else fail "$1" "$OUT/diff"; fi; }

echo "theme_builder tests ($BIN)"

# The theme is written next to the input -> work on a copy
cp "$DATA/general.themetxt" "$OUT/general.themetxt"
run_ok "theme" "$OUT/general.themetxt"
same   "theme: expected output" "$EXPECTED/general.themebin" "$OUT/general.themebin"

run_ok "layout with output path" "$DATA/hud.layouttxt" "$OUT/hud.layoutbin"
same   "layout: expected output" "$EXPECTED/hud.layoutbin" "$OUT/hud.layoutbin"

cp "$DATA/hud.layouttxt" "$OUT/hud2.layouttxt"
run_ok "layout next to the input" "$OUT/hud2.layouttxt"
same   "layout next to the input: same output" "$EXPECTED/hud.layoutbin" "$OUT/hud2.layoutbin"

if "$BIN" > "$OUT/log" 2>&1; then fail "no arguments (expected an error)" "$OUT/log"; else pass "no arguments"; fi

echo "$PASSED passed, $FAILED failed"
exit $FAILED
