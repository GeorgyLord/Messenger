#!/bin/bash

# Находим абсолютный путь к папке, в которой лежит сам run.sh
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# (Опционально) Добавляем путь к DLL Qt, если они не в системном PATH
export PATH="/c/msys64/ucrt64/bin:$PATH"
# или:
# export PATH="/ucrt64/bin:$PATH"

# Когда нужно создать или обновить build
# cmake -B build -G "MinGW Makefiles" -DBUILD_TESTING=OFF

# Если нужно собрать exe
cmake --build build -j4

# Посик .exe
# find build -maxdepth 2 -name "*.exe"
# pwd

# Запускаем .exe относительно расположения скрипта
"$SCRIPT_DIR/../build/appApp.exe" "$@"

# ./../build/appApp.exe







