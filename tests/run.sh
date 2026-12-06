#!/bin/sh
# Runs the logic tests with the normal compiler of this machine (Linux or macOS), with AddressSanitizer
# and UndefinedBehaviorSanitizer, against the small <windows.h> stand-in in tests/stub/.
# On Windows, build.sh builds the same tests as build/test_topology.exe against the real headers.
set -eu
cd "$(dirname "$0")/.."
CC=${CC:-cc}
mkdir -p build
"$CC" -std=c11 -D_GNU_SOURCE -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all \
  -I tests/stub tests/test_topology.c src/topology.c -o build/test_topology
./build/test_topology
