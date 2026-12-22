#!/bin/bash
# Compila o mod no Linux para o GD de Windows (Proton). Uso: ./build.sh
# Ferramentas em ~/.local/share/geode-toolchain (clang-cl, lld, cmake, SDK do Windows via xwin, SDK do Geode).
set -e
cd "$(dirname "$0")"
. "$HOME/.local/share/geode-toolchain/env.sh"
export CPM_SOURCE_CACHE="$T/cpm" GEODE_BINDINGS_REPO_PATH="$T/bindings"
B="${BUILD_DIR:-$HOME/.cache/umacompanions-gd-build}"
[ -f "$B/build.ninja" ] || cmake -S . -B "$B" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE="$T/clang-cl-msvc.cmake" \
  -DGEODE_DONT_INSTALL_MODS=ON -DFMT_MODULE=OFF -DCMAKE_CXX_SCAN_FOR_MODULES=OFF -DCMAKE_MAKE_PROGRAM="$T/bin/ninja" -DGEODE_CLI="$T/bin/geode"
if [ -n "$UMA_TEST" ]; then
  # build de teste: fica só na pasta de build
  cmake -DUMA_TEST=ON "$B" >/dev/null; cmake --build "$B"; cp "$B/lucas.umacompanions.geode" "$B/teste.geode"; echo "OK -> $B/teste.geode"; exit
fi
cmake -DUMA_TEST=OFF "$B" >/dev/null
cmake --build "$B"
mkdir -p ../arquivos/geode/mods
cp "$B/lucas.umacompanions.geode" ../arquivos/geode/mods/
echo "OK -> arquivos/geode/mods/lucas.umacompanions.geode"
