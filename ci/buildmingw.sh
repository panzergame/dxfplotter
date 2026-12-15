#! /bin/bash

set -x
set -e

# store repo root as variable
REPO_ROOT=$(readlink -f $(dirname $(dirname $0)))

# the preset resolves its binary directory relative to the repo root
cd "$REPO_ROOT"

# generate release name
COMMIT=$(git rev-parse --short HEAD)
BRANCH=$(git rev-parse --abbrev-ref HEAD)
VERSION=${BRANCH##*/}
RELEASE_NAME="dxfplotter-$VERSION-$COMMIT-x86_64-windows"

BUILD_DIR=build-mingw
# Same Qt as the ci-mingw preset
QT_DIR=/opt/qt/6.12.0/llvm-mingw_64
MINGW_SYSROOT="$LLVM_MINGW/x86_64-w64-mingw32"

cmake --preset ci-mingw
cmake --build $BUILD_DIR

python3 ci/deploymingw.py \
	--executable $BUILD_DIR/dxfplotter.exe \
	--qt-dir $QT_DIR \
	--search-dir /opt/ortools/bin \
	--search-dir "$MINGW_SYSROOT/bin" \
	--system-lib-dir "$MINGW_SYSROOT/lib" \
	--output "$RELEASE_NAME"
