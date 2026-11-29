#!/usr/bin/env bash
set -euo pipefail
build="$1"
shift
case "$CI_PROFILE" in
  windows-llvm-mingw-*) preset=windows-release ;;
  android-x64) preset=android-x64 ;;
  android-arm64) preset=android-arm64 ;;
  linux-*|macos-*) preset=native-release ;;
  *) echo "Unsupported SDK profile: $CI_PROFILE" >&2; exit 1 ;;
esac
flags=(
  -DCMAKE_C_COMPILER_LAUNCHER=ccache
  -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
  "-DBUILD_TESTING=$CI_TESTS"
)
case "$CI_SANITIZER" in
  asan-ubsan)
    flags+=(-DCMAKE_BUILD_TYPE=Debug -DTURBOSCXML_ENABLE_FUZZ_TESTS=ON
      "-DCMAKE_C_FLAGS=-fsanitize=address,undefined -fno-omit-frame-pointer"
      "-DCMAKE_CXX_FLAGS=-fsanitize=address,undefined -fno-omit-frame-pointer"
      "-DCMAKE_EXE_LINKER_FLAGS=-fsanitize=address,undefined"
      "-DCMAKE_SHARED_LINKER_FLAGS=-fsanitize=address,undefined"
      "-DCMAKE_MODULE_LINKER_FLAGS=-fsanitize=address,undefined")
    ;;
  tsan)
    flags+=(-DCMAKE_BUILD_TYPE=RelWithDebInfo
      "-DCMAKE_C_FLAGS=-fsanitize=thread -fno-omit-frame-pointer"
      "-DCMAKE_CXX_FLAGS=-fsanitize=thread -fno-omit-frame-pointer"
      "-DCMAKE_EXE_LINKER_FLAGS=-fsanitize=thread"
      "-DCMAKE_SHARED_LINKER_FLAGS=-fsanitize=thread"
      "-DCMAKE_MODULE_LINKER_FLAGS=-fsanitize=thread")
    ;;
  none) ;;
esac
cmake --preset "$preset" -B "$build" "${flags[@]}" "$@"
