#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp -o build/mirror -Wl,-l:libSDL2-2.0.so.0 -Wl,-l:libGL.so.1
