#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="${1:-build-mull}"

cleanup() {
    rm -rf "$BUILD_DIR"
}
trap cleanup EXIT

cmake -S . -B "$BUILD_DIR" -DCMAKE_C_COMPILER=clang-19 -DENABLE_MULL=ON
cmake --build "$BUILD_DIR"
ctest --test-dir "$BUILD_DIR" --output-on-failure

mull-runner-19 --timeout=5000 "./$BUILD_DIR/unit_tests"
mull-runner-19 --no-cache --timeout=5000 --allow-surviving --test-program "./$BUILD_DIR/integration_tests" "./$BUILD_DIR/lab08" "./$BUILD_DIR/lab08" integration_cases
