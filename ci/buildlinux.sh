#! /bin/bash

set -x
set -e

# store repo root as variable
REPO_ROOT=$(readlink -f $(dirname $(dirname $0)))

# the preset resolves its binary directory relative to the repo root
cd "$REPO_ROOT"

# configure build files with CMake
cmake --preset ci-build-test-coverage
cmake --build build

# Test project
ctest --test-dir build -VV

# Generate coverage report
coveralls -r . -b build -i src --gcov 'llvm-cov-20 gcov' --gcov-options '\-lp'