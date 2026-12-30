#!/usr/bin/env sh
set -eu
CXX="${CXX:-c++}"
COMMON="-std=c++17 -Wall -Wextra -Werror -pedantic"
"$CXX" $COMMON -Iengine/include engine/src/engine_core.cpp engine/src/engine_runtime.cpp engine/tests/engine_core_test.cpp -o "${TMPDIR:-/tmp}/bt3_engine_core_test"
"${TMPDIR:-/tmp}/bt3_engine_core_test"
"$CXX" $COMMON -Iengine/include engine/src/engine_runtime.cpp engine/tests/engine_runtime_test.cpp -o "${TMPDIR:-/tmp}/bt3_engine_runtime_test"
"${TMPDIR:-/tmp}/bt3_engine_runtime_test"
"$CXX" $COMMON -Iengine/include engine/src/iso9660_reader.cpp engine/tests/iso9660_reader_test.cpp -o "${TMPDIR:-/tmp}/bt3_iso9660_test"
"${TMPDIR:-/tmp}/bt3_iso9660_test"
echo "PASS: C++ core, runtime, and ISO-9660 metadata tests"
