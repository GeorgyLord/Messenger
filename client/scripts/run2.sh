#!/bin/bash
set -e  # Остановить скрипт сразу, если cmake или сборка выдадут ошибку

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CLIENT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

export PATH="/c/msys64/ucrt64/bin:$PATH"

# Переходим в client/, чтобы cmake видел CMakeLists.txt и создавал client/build
cd "$CLIENT_DIR"

cmake -B build -G "MinGW Makefiles" -DBUILD_TESTING=OFF
cmake --build build -j4

# Запускаем собранный exe
./build/appApp.exe "$@"
