#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
binary=$(mktemp /tmp/jarvis-tests.XXXXXX)
trap 'rm -f "$binary"' EXIT
${CXX:-c++} -std=c++11 -Wall -Wextra -Werror -I include src/Robot.cpp src/Drive.cpp src/Arm.cpp tests/test_controller.cpp -o "$binary"
"$binary"

