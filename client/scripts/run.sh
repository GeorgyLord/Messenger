# cmake -B build -G "MinGW Makefiles" -DBUILD_TESTING=OFF

cmake --build build -j4

# find build -maxdepth 2 -name "*.exe"
# pwd
./build/appApp.exe