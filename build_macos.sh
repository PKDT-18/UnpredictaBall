
#!/bin/bash

set -e

cd "$(dirname "$0")"

echo "Preparing UnpredictaBall for macOS..."

if ! command -v clang >/dev/null 2>&1; then
    echo "Error: Clang is not installed."
    echo "Install Xcode Command Line Tools using: xcode-select --install"
    exit 1
fi

if ! command -v brew >/dev/null 2>&1; then
    echo "Error: Homebrew is not installed."
    exit 1
fi

if ! command -v gmake >/dev/null 2>&1; then
    echo "Installing GNU Make..."
    brew install make
fi

if ! command -v gmake >/dev/null 2>&1; then
    echo "Error: GNU Make (gmake) is not available."
    exit 1
fi

if ! brew list raylib >/dev/null 2>&1; then
    echo "Installing raylib..."
    brew install raylib
fi

RAYLIB_PATH="$(brew --prefix raylib)"

rm -f src/*.o
rm -f src/screens/*.o
rm -f *.o

gmake PLATFORM=PLATFORM_DESKTOP \
     RAYLIB_PATH="$RAYLIB_PATH" \
     BUILD_MODE=RELEASE

echo "Build completed!"
