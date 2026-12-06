#!/bin/sh
# Builds DisplayWarden.exe and the test program with MinGW-w64, on Linux (sudo apt install
# gcc-mingw-w64-x86-64) or on Windows in an MSYS2 MinGW64 shell or with WinLibs (its bin folder in
# PATH, for example in Git Bash). Output goes to build/.
set -eu
cd "$(dirname "$0")"
CC=${CC:-x86_64-w64-mingw32-gcc}
WINDRES=${WINDRES:-x86_64-w64-mingw32-windres}
# On Windows the tools often have only their short names (WinLibs has the long gcc name but not the
# long windres name), so each one is checked on its own.
command -v "$CC" >/dev/null 2>&1 || CC=gcc
command -v "$WINDRES" >/dev/null 2>&1 || WINDRES=windres
FLAGS="-std=c11 -O2 -Wall -Wextra -Wno-unused-parameter -Wno-cast-function-type -Werror -static -s"
FLAGS="$FLAGS -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wl,--dynamicbase,--nxcompat,--high-entropy-va"
LIBS="-luser32 -lshell32 -ladvapi32 -lkernel32 -lssp"
mkdir -p build
# Some Windows toolchains (WinLibs) link their own default manifest into every program. Next to
# res/app.manifest the exe would then have two manifests, and Windows might take the wrong one (no
# per-monitor DPI awareness, old controls). An empty default-manifest.o in a -B folder takes its place.
NOMANIFEST=""
case "$("$CC" -print-file-name=default-manifest.o)" in
  */*|*\\*)
    mkdir -p build/no-default-manifest
    printf '' | "$CC" -x c -c - -o build/no-default-manifest/default-manifest.o
    NOMANIFEST="-Bbuild/no-default-manifest/" ;;
esac
"$WINDRES" res/app.rc -O coff -o build/app.res.o
"$CC" $FLAGS $NOMANIFEST -municode -mwindows src/main.c src/display.c src/strings.c src/topology.c build/app.res.o -o build/DisplayWarden.exe $LIBS
"$CC" $FLAGS -mconsole tests/test_topology.c src/topology.c -o build/test_topology.exe
echo "Built build/DisplayWarden.exe and build/test_topology.exe"
