#!/usr/bin/env bash
set -euo pipefail
action=$1
graph=$2
case "$CI_PROFILE" in
  windows-llvm-mingw-*) platform=windows-${CI_PROFILE##*-}; compiler=llvm-mingw ;;
  linux-clang-*) platform=linux-${CI_PROFILE##*-}; compiler=clang ;;
  macos-clang-*) platform=macos-${CI_PROFILE##*-}; compiler=clang ;;
  android-*) platform=$CI_PROFILE; compiler=clang ;;
  *) echo "Unsupported SDK profile $CI_PROFILE" >&2; exit 1 ;;
esac
preset=full
if [[ $graph == core ]]; then preset=ci-core
elif [[ $CI_SANITIZER == asan-ubsan ]]; then preset=full-asan
fi
args=(--preset "$preset" --platform "$platform" --compiler "$compiler" --build-dir "build/$graph")
case "$action" in
  build) if [[ $CI_TESTS == ON ]]; then args+=(--tests); fi ;;
  test) ;;
  install) args+=(--components runtime,dev --prefix "stage/sdk/$CI_PROFILE") ;;
  *) echo "Unsupported Slate command $action" >&2; exit 1 ;;
esac
exec slate "$action" "${args[@]}"
