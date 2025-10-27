@echo off
if not exist build mkdir build
g++ -static -static-libgcc -static-libstdc++ -o build\DepViz.exe src\DepViz.cpp -lcurl
if %errorlevel% neq 0 (
    echo Error Compilation!
    pause
    exit /b 1
)
cd build
DepViz.exe
cd ..