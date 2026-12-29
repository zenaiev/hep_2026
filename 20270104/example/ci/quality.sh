#!/bin/sh
# Checks that need no special build: formatting, Valgrind, documentation.
# Used by both GitHub and GitLab CI; can also be run by hand.
set -eu
cd "$(dirname "$0")/.."

echo "== Formatting"
clang-format --dry-run --Werror app/*.cpp src/*.cpp include/zpeak/*.h tests/*.cpp tests/*.h

echo "== Valgrind"
cmake -S . -B zpeak-files-default
cmake --build zpeak-files-default
# Only the test without ROOT: ROOT itself needs a list of known false alarms.
valgrind --error-exitcode=1 --leak-check=full zpeak-files-default/tests/test_kinematics

echo "== Documentation"
cmake --build zpeak-files-default --target docs
