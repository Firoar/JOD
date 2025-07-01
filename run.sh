#!/usr/bin/env bash

# Exit on error
set -e

# Compile all sources
g++ -std=c++17 -o my_compiler main.cpp lexer/lexer.cpp lexer/utilities.cpp

echo "Build completed successfully."
