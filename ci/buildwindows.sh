#! /bin/bash

set -x
set -e

# store repo root as variable
REPO_ROOT=$(readlink -f $(dirname $(dirname $0)))

# the preset resolves its binary directory relative to the repo root
cd "$REPO_ROOT"

# configure build files with CMake
cmake --preset ci-build-mingw
cmake --build build
