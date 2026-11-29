#!/bin/bash


export PATH="/c/msys64/ucrt64/bin:$PATH"

# cmake -B build -G "MinGW Makefiles" -DBUILD_TESTING=OFF

# Если нужно собрать exe
# cmake --build build -j4

# find build -maxdepth 2 -name "*.exe"
# pwd

./../build/appApp.exe