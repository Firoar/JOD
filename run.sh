#!/usr/bin/env bash

set -e

DIR="build"
EXE="/my_compiler"

if [ ! -d "${DIR}" ]; then
    mkdir "${DIR}"
fi
# mkdir "${DIR}"
cd "${DIR}"

if [ -x "$.{EXE}" ]; then
    rm -rf "$.{EXE}"
fi

cmake ..
# make VERBOSE=1
make

cd ..
"./${DIR}${EXE}"


rm -rf "./${DIR}/${EXE}"
