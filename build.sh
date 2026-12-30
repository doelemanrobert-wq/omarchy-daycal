#!/bin/bash
# Builds the drawing program as ./draw. Needs gcc, pkgconf, cairo, freetype2, harfbuzz and libjpeg-turbo.
set -euo pipefail
cd "$(dirname "$(realpath "$0")")"
if [[ -x draw && -z $(find engine build.sh -newer draw -print -quit) ]]; then echo "The drawing program is up to date."; exit 0; fi
trap 'rm -f .draw.new' EXIT
g++ -std=c++20 -O3 -Wall -Wextra engine/*.cpp -o .draw.new $(pkg-config --cflags --libs cairo cairo-ft freetype2 harfbuzz libjpeg) -pthread
mv .draw.new draw
echo "The drawing program is built."
