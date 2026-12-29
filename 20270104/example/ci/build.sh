#!/bin/sh
# Configure, build and test zpeak. Used by both GitHub and GitLab CI.
# Usage: ci/build.sh [default|strict|sanitize|tidy]
set -eu
cd "$(dirname "$0")/.."

variant=${1:-default}
dir=zpeak-files-$variant

case $variant in
default)
  cmake -S . -B "$dir"
  ;;
strict) # many warnings, every warning is an error
  cmake -S . -B "$dir" \
    -DCMAKE_CXX_FLAGS="-Wall -Wextra -Wpedantic -Wshadow" \
    -DCMAKE_Fortran_FLAGS="-Wall -Wextra" \
    -DCMAKE_COMPILE_WARNING_AS_ERROR=ON
  ;;
sanitize) # memory errors and undefined behaviour
  cmake -S . -B "$dir" -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-sanitize-recover=all"
  export ASAN_OPTIONS=detect_leaks=0 # ROOT keeps some memory until the end
  ;;
tidy) # static analysis, the checks are listed in .clang-tidy
  cmake -S . -B "$dir" -DCMAKE_CXX_COMPILER=clang++ \
    -DCMAKE_CXX_CLANG_TIDY="clang-tidy;--warnings-as-errors=*"
  ;;
*)
  echo "Unknown variant: $variant" >&2
  exit 2
  ;;
esac

cmake --build "$dir"
ctest --test-dir "$dir" --output-on-failure
