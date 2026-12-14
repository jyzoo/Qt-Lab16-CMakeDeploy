#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
PROJECT_ROOT="$(pwd -P)"
BUILD_DIR="${1:-build/release}"
DIST_DIR="${2:-dist/linux}"
case "$DIST_DIR" in dist/*) ;; *) echo "Refusing to install outside dist/: $DIST_DIR" >&2; exit 2 ;; esac
mkdir -p "$(dirname "$DIST_DIR")"
DIST_PARENT="$(cd "$(dirname "$DIST_DIR")" && pwd -P)"
case "$DIST_PARENT" in "$PROJECT_ROOT/dist"|"$PROJECT_ROOT/dist"/*) ;; *) echo "Refusing to remove outside project dist/: $DIST_DIR" >&2; exit 2 ;; esac
cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" --parallel
rm -rf -- "$DIST_DIR"
cmake --install "$BUILD_DIR" --prefix "$DIST_DIR"
echo "Linux installation tree prepared at $DIST_DIR"
echo "Run: $DIST_DIR/bin/DeployDemo"
echo "Optional AppImage: see the commented linuxdeploy example in README.md."
