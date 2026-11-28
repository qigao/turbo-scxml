#!/usr/bin/env bash
set -euo pipefail
build="$1"
shift
flags=(
  -G Ninja
  -DCMAKE_BUILD_TYPE=Release
  -DCMAKE_C_COMPILER_LAUNCHER=ccache
  -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
  "-DCMAKE_PREFIX_PATH=$VCPKG_INSTALLED_DIR/$CI_TRIPLET"
  "-DVCPKG_INSTALLED_DIR=$VCPKG_INSTALLED_DIR"
  "-DVCPKG_TARGET_TRIPLET=$CI_TRIPLET"
  "-DBUILD_TESTING=$CI_TESTS"
  -DTURBOSCXML_ENABLE_QUICKJS=ON
  -DTURBOSCXML_ENABLE_PLUGIN=ON
  -DTURBOSCXML_ENABLE_VOICEXML_CMETA=ON
  -DTURBOSCXML_ENABLE_HOST=ON
  -DTURBOSCXML_ENABLE_CNET_EVENT_IO=ON
  -DTURBOSCXML_ENABLE_CHTTP_RESOURCE=ON
  -DTURBOSCXML_ENABLE_CHTTP_EVENT_IO=ON
  -DTURBOSCXML_ENABLE_COMPONENT=OFF
)
case "$CI_PROFILE" in
  windows-llvm-mingw-*)
    flags+=("-DCMAKE_C_COMPILER=$LLVM_MINGW_ROOT/bin/$LLVM_MINGW_TARGET-clang.exe"
            "-DCMAKE_CXX_COMPILER=$LLVM_MINGW_ROOT/bin/$LLVM_MINGW_TARGET-clang++.exe")
    ;;
  android-*)
    flags+=("-DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_LATEST_HOME/build/cmake/android.toolchain.cmake"
            "-DANDROID_ABI=$CI_ANDROID_ABI" -DANDROID_PLATFORM=android-26
            -DANDROID_STL=c++_shared
            -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=BOTH)
    ;;
  linux-*|macos-*)
    flags+=(-DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++)
    ;;
esac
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
cmake -S . -B "$build" "${flags[@]}" "$@"
