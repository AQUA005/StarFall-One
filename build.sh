#!/bin/bash
# Builds the C++ game into ONE web page: StarFall.html
# Needs Emscripten (the C++ -> web compiler) installed in ~/emsdk
cd "$(dirname "$0")"
source ~/emsdk/emsdk_env.sh > /dev/null 2>&1

# WASM=1 -> WebAssembly (fast, default).  Run "./build.sh js" for a plain-JavaScript build.
TARGET="-sWASM=1 -sSINGLE_FILE=1"
if [ "$1" == "js" ]; then TARGET="-sWASM=0"; fi

em++ game/game.cpp -O2 -std=c++17 \
  $TARGET \
  -sALLOW_MEMORY_GROWTH=1 \
  -sMINIFY_HTML=0 \
  -sEXPORTED_RUNTIME_METHODS=UTF8ToString \
  '-sDEFAULT_LIBRARY_FUNCS_TO_INCLUDE=$UTF8ToString' \
  --shell-file game/shell.html \
  -o StarFall.html && python3 game/pack_assets.py StarFall.html && echo "Done! Open StarFall.html in a browser."
