#!/bin/sh
# Builds DisplayWarden.exe, DisplayWarden-setup.exe (which carries the program inside) and the test
# programs with MinGW-w64, on Linux (sudo apt install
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
# the windows: GDI+ for shapes, the common controls, COM for shortcuts and the folder picker
UI_LIBS="-lgdiplus -lcomctl32 -lgdi32 -lole32 -luuid"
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
UI="src/ui.c src/strings.c"
"$CC" $FLAGS $NOMANIFEST -municode -mwindows src/main.c src/window.c src/display.c src/topology.c $UI \
  build/app.res.o -o build/DisplayWarden.exe $LIBS $UI_LIBS
# the setup embeds the program just built (res/setup.rc), so it comes second
"$WINDRES" res/setup.rc -O coff -o build/setup.res.o
"$CC" $FLAGS $NOMANIFEST -municode -mwindows src/setup.c $UI build/setup.res.o \
  -o build/DisplayWarden-setup.exe $LIBS $UI_LIBS
"$CC" $FLAGS -mconsole tests/test_topology.c src/topology.c -o build/test_topology.exe
# pictures of both windows (build/preview.exe <folder>): for checking the design and for docs/. With the
# program's manifest, so its windows get the same controls as the real ones (build/preview.exe --live).
"$CC" $FLAGS $NOMANIFEST -municode -mconsole -DDW_PREVIEW tests/preview.c src/window.c src/setup.c src/topology.c \
  $UI build/app.res.o -o build/preview.exe $LIBS $UI_LIBS
echo "Built build/DisplayWarden.exe, build/DisplayWarden-setup.exe, build/test_topology.exe and build/preview.exe"
