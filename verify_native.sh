#!/usr/bin/env sh
set -eu
CXX="${CXX:-c++}"
OUT="${TMPDIR:-/tmp}/bt3_engine_core_test"
"$CXX" -std=c++17 -Wall -Wextra -Werror -pedantic \
  -Iengine/include engine/src/engine_core.cpp engine/tests/engine_core_test.cpp \
  -o "$OUT"
"$OUT"
echo "PASS: C++ core smoke tests"
