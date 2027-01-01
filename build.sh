#!/bin/bash
set -e

g++ -std=c++17 -Wall -Wextra -Iinclude \
    src/main.cpp src/chip8.cpp src/display.cpp \
    -o chip8 $(sdl2-config --cflags --libs)

echo "Build successful!"

