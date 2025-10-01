@echo off
REM Social Network Graph System Build Script for Windows

echo 🌐 Building Social Network Graph System...

REM Create build directory
if not exist build mkdir build
cd build

REM Configure with CMake
echo 📋 Configuring with CMake...
cmake .. -G "Visual Studio 16 2019" -A x64

REM Build the project
echo 🔨 Building project...
cmake --build . --config Release

REM Check if build was successful
if %ERRORLEVEL% EQU 0 (
    echo ✅ Build successful!
    echo.
    echo 🚀 To run the program:
    echo    .\Release\social_graph.exe
    echo.
    echo 🧪 To run tests:
    echo    .\Release\social_graph_tests.exe
    echo.
    echo 📁 Build files are in the 'build' directory
) else (
    echo ❌ Build failed!
    exit /b 1
)
