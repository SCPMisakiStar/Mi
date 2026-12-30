#!/usr/bin/env sh
set -eu
CXX="${CXX:-c++}"
COMMON="-std=c++17 -Wall -Wextra -Werror -pedantic"
"$CXX" $COMMON -Iengine/include engine/src/engine_core.cpp engine/src/engine_runtime.cpp engine/tests/engine_core_test.cpp -o "${TMPDIR:-/tmp}/bt3_engine_core_test"
"${TMPDIR:-/tmp}/bt3_engine_core_test"
"$CXX" $COMMON -Iengine/include engine/src/engine_runtime.cpp engine/tests/engine_runtime_test.cpp -o "${TMPDIR:-/tmp}/bt3_engine_runtime_test"
"${TMPDIR:-/tmp}/bt3_engine_runtime_test"
echo "PASS: C++ core and runtime tests"
