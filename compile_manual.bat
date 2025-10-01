@echo off
echo 🌐 Compiling Social Network Graph System manually...

REM Check if g++ is available
where g++ >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ❌ g++ compiler not found!
    echo Please install MinGW-w64 or Visual Studio
    echo See docs/INSTALLATION.md for detailed instructions
    pause
    exit /b 1
)

REM Create build directory
if not exist build mkdir build
cd build

echo 📋 Compiling source files...

REM Compile all source files
g++ -std=c++17 -Wall -Wextra -O2 ^
    ../src/main.cpp ^
    ../src/SocialGraph.cpp ^
    ../src/SocialGraphUtils.cpp ^
    ../src/data_structures/CustomHashTable.cpp ^
    ../src/data_structures/CircularQueue.cpp ^
    ../src/data_structures/MinHeap.cpp ^
    ../src/data_structures/MaxHeap.cpp ^
    ../src/data_structures/DoublyLinkedList.cpp ^
    ../src/data_structures/MemoryPool.cpp ^
    ../src/nodes/UserNode.cpp ^
    ../src/nodes/FriendNode.cpp ^
    ../src/nodes/NotificationNode.cpp ^
    -I../include ^
    -o social_graph.exe

if %ERRORLEVEL% EQU 0 (
    echo ✅ Compilation successful!
    echo.
    echo 🚀 Running the program...
    echo.
    social_graph.exe
) else (
    echo ❌ Compilation failed!
    echo Please check the error messages above
    pause
)
