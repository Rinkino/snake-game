#!/bin/bash
clang++ -std=c++17 \
    -I/usr/local/Cellar/sfml/3.0.2/include \
    -L/usr/local/Cellar/sfml/3.0.2/lib \
    src/main.cpp \
    -lsfml-graphics -lsfml-window -lsfml-system \
    -Wl,-rpath,/usr/local/Cellar/sfml/3.0.2/lib \
    -o snake-game && ./snake-game
