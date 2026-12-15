#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."

# macOS 上可直接使用 CLion 自带的工具，不要求额外配置 PATH。
if ! command -v cmake >/dev/null; then
    tools=/Applications/CLion.app/Contents/bin
    for arch in aarch64 x64; do
        if [[ -x "$tools/cmake/mac/$arch/bin/cmake" ]]; then
            export PATH="$tools/cmake/mac/$arch/bin:$tools/ninja/mac/$arch:$PATH"
            break
        fi
    done
fi
if ! command -v cmake >/dev/null; then
    echo "CMake 3.20+ is required. You can also use CLion > All Tests." >&2
    exit 1
fi

mode=debug
sanitize=OFF
if [[ "${SANITIZE:-0}" == 1 ]]; then
    mode=asan
    sanitize=ON
fi
build="build/verify-$mode"
if [[ ! -f "$build/CMakeCache.txt" ]] && command -v ninja >/dev/null; then
    export CMAKE_GENERATOR="${CMAKE_GENERATOR:-Ninja}"
fi
cmake -S . -B "$build" -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS="$sanitize" -DBUILD_TESTING=ON
cmake --build "$build" --parallel 4
ctest --test-dir "$build" --output-on-failure
