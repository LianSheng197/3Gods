#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SOURCE_FILE="$SCRIPT_DIR/main.cpp"
BIN_DIR="$SCRIPT_DIR/bin"
OUTPUT_FILE="$BIN_DIR/main"

mkdir -p "$BIN_DIR"
g++ -std=c++17 -Wall -Wextra -O2 "$SOURCE_FILE" -o "$OUTPUT_FILE"
"$OUTPUT_FILE" "$@"
