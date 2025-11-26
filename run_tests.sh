#!/usr/bin/env bash
set -euo pipefail

CXX=${CXX:-g++}
CXXFLAGS="-std=c++17 -O2 -Wall -Wextra -Wpedantic"

echo "[Build] Compiling tests..."
$CXX $CXXFLAGS -Isrc tests/test_all.cpp -o .test_runner

echo "[Run] Executing tests..."
./.test_runner
status=$?

echo
if [[ $status -eq 0 ]]; then
  echo "[OK] Test run succeeded."
else
  echo "[ERR] Test run failed with status $status."
fi

exit $status
