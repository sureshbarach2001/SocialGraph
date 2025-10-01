# 🚀 Installation Guide - Social Network Graph System

## Overview

This guide provides step-by-step instructions for installing, building, and running the Social Network Graph System on various platforms. The system is designed to be cross-platform compatible with minimal external dependencies.

## 📋 Table of Contents

1. [System Requirements](#system-requirements)
2. [Quick Start](#quick-start)
3. [Detailed Installation](#detailed-installation)
4. [Platform-Specific Instructions](#platform-specific-instructions)
5. [Dependencies](#dependencies)
6. [Build Configuration](#build-configuration)
7. [Testing Installation](#testing-installation)
8. [Troubleshooting](#troubleshooting)
9. [Uninstallation](#uninstallation)

---

## System Requirements

### Minimum Requirements

#### Hardware
- **CPU**: 1.0 GHz processor (x86_64 or ARM64)
- **RAM**: 512 MB available memory
- **Storage**: 100 MB free disk space
- **Network**: Not required (standalone application)

#### Software
- **Operating System**: 
  - Windows 10/11 (x64)
  - macOS 10.15+ (x64/ARM64)
  - Linux (Ubuntu 18.04+, CentOS 7+, Debian 9+)
- **Compiler**: C++17 compatible compiler
- **Build System**: CMake 3.10 or higher

### Recommended Requirements

#### Hardware
- **CPU**: 2.0+ GHz multi-core processor
- **RAM**: 2+ GB available memory
- **Storage**: 500+ MB free disk space
- **Network**: Internet connection for downloading dependencies

#### Software
- **Operating System**: Latest stable version
- **Compiler**: Latest stable version
- **Build System**: CMake 3.20 or higher
- **IDE**: Visual Studio Code, CLion, or similar

---

## Quick Start

### 🚀 One-Command Installation

#### Linux/macOS
```bash
# Download and build in one command
git clone <repository-url> && cd social_graph && ./build.sh && ./build/social_graph
```

#### Windows
```cmd
# Download and build in one command
git clone <repository-url> && cd social_graph && build.bat && build\Release\social_graph.exe
```

### 📦 Pre-built Binaries (Coming Soon)

#### Download Links
- **Windows x64**: `social_graph_windows_x64.zip`
- **macOS x64**: `social_graph_macos_x64.tar.gz`
- **macOS ARM64**: `social_graph_macos_arm64.tar.gz`
- **Linux x64**: `social_graph_linux_x64.tar.gz`

#### Installation Steps
1. Download appropriate binary for your platform
2. Extract to desired location
3. Run executable directly

---

## Detailed Installation

### Step 1: Prerequisites Installation

#### Windows

##### Option A: Visual Studio (Recommended)
1. **Download Visual Studio 2022 Community** (free)
   - Go to https://visualstudio.microsoft.com/downloads/
   - Download Visual Studio Community 2022
   - Run installer

2. **Select Workloads**:
   - ✅ Desktop development with C++
   - ✅ CMake tools for C++

3. **Install CMake** (if not included):
   - Download from https://cmake.org/download/
   - Add to PATH during installation

##### Option B: MinGW-w64
1. **Download MSYS2**:
   - Go to https://www.msys2.org/
   - Download and install MSYS2

2. **Install Development Tools**:
   ```bash
   pacman -S mingw-w64-x86_64-gcc
   pacman -S mingw-w64-x86_64-cmake
   pacman -S mingw-w64-x86_64-make
   ```

#### macOS

##### Option A: Xcode Command Line Tools
1. **Install Xcode Command Line Tools**:
   ```bash
   xcode-select --install
   ```

2. **Install CMake**:
   ```bash
   # Using Homebrew (recommended)
   brew install cmake
   
   # Or download from https://cmake.org/download/
   ```

##### Option B: Homebrew (Recommended)
1. **Install Homebrew**:
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

2. **Install Development Tools**:
   ```bash
   brew install cmake gcc
   ```

#### Linux

##### Ubuntu/Debian
```bash
# Update package list
sudo apt update

# Install development tools
sudo apt install build-essential cmake git

# Install optional tools
sudo apt install valgrind gdb
```

##### CentOS/RHEL/Fedora
```bash
# Install development tools
sudo yum groupinstall "Development Tools"
sudo yum install cmake git

# Or for newer versions
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake git
```

##### Arch Linux
```bash
# Install development tools
sudo pacman -S base-devel cmake git

# Install optional tools
sudo pacman -S valgrind gdb
```

### Step 2: Source Code Download

#### Using Git (Recommended)
```bash
# Clone repository
git clone <repository-url>
cd social_graph

# Verify structure
ls -la
```

#### Download ZIP
1. Go to repository page
2. Click "Code" → "Download ZIP"
3. Extract to desired location
4. Open terminal in extracted folder

### Step 3: Build System

#### Automatic Build (Recommended)
```bash
# Linux/macOS
./build.sh

# Windows
build.bat
```

#### Manual Build
```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build project
cmake --build . --config Release

# Run executable
./social_graph  # Linux/macOS
# or
.\Release\social_graph.exe  # Windows
```

### Step 4: Verification

#### Test Installation
```bash
# Run the program
./social_graph

# Should display welcome message and main menu
```

#### Run Tests (Optional)
```bash
# Build tests
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug

# Run tests
./social_graph_tests
```

---

## Platform-Specific Instructions

### Windows Installation

#### Visual Studio 2022
1. **Open Visual Studio 2022**
2. **Open Folder**: File → Open → Folder → Select `social_graph` folder
3. **Configure**: CMake will auto-configure
4. **Build**: Build → Build All
5. **Run**: Debug → Start Debugging

#### Command Line (PowerShell)
```powershell
# Navigate to project directory
cd C:\path\to\social_graph

# Create build directory
mkdir build
cd build

# Configure
cmake .. -G "Visual Studio 16 2019" -A x64

# Build
cmake --build . --config Release

# Run
.\Release\social_graph.exe
```

#### MinGW-w64 (MSYS2)
```bash
# Open MSYS2 terminal
cd /c/path/to/social_graph

# Create build directory
mkdir build
cd build

# Configure
cmake .. -G "MinGW Makefiles"

# Build
cmake --build .

# Run
./social_graph.exe
```

### macOS Installation

#### Xcode Command Line Tools
```bash
# Install command line tools
xcode-select --install

# Navigate to project
cd /path/to/social_graph

# Build
./build.sh

# Run
./build/social_graph
```

#### Homebrew
```bash
# Install dependencies
brew install cmake gcc

# Navigate to project
cd /path/to/social_graph

# Build
./build.sh

# Run
./build/social_graph
```

### Linux Installation

#### Ubuntu/Debian
```bash
# Install dependencies
sudo apt update
sudo apt install build-essential cmake git

# Navigate to project
cd /path/to/social_graph

# Build
./build.sh

# Run
./build/social_graph
```

#### CentOS/RHEL/Fedora
```bash
# Install dependencies
sudo yum groupinstall "Development Tools"
sudo yum install cmake git

# Navigate to project
cd /path/to/social_graph

# Build
./build.sh

# Run
./build/social_graph
```

#### Arch Linux
```bash
# Install dependencies
sudo pacman -S base-devel cmake git

# Navigate to project
cd /path/to/social_graph

# Build
./build.sh

# Run
./build/social_graph
```

---

## Dependencies

### Required Dependencies

#### Build System
- **CMake 3.10+**: Cross-platform build system
- **C++17 Compiler**: GCC 7+, Clang 5+, or MSVC 2017+

#### Runtime Dependencies
- **C++ Standard Library**: Provided by compiler
- **No external libraries**: Self-contained application

### Optional Dependencies

#### Testing
- **Google Test**: For unit testing
  ```bash
  # Ubuntu/Debian
  sudo apt install libgtest-dev
  
  # macOS
  brew install googletest
  
  # Windows (vcpkg)
  vcpkg install gtest
  ```

#### Development Tools
- **Valgrind**: Memory debugging (Linux)
  ```bash
  sudo apt install valgrind
  ```

- **AddressSanitizer**: Memory error detection
  ```bash
  # Built into GCC/Clang
  cmake .. -DCMAKE_CXX_FLAGS="-fsanitize=address"
  ```

- **Clang-format**: Code formatting
  ```bash
  # Ubuntu/Debian
  sudo apt install clang-format
  
  # macOS
  brew install clang-format
  
  # Windows
  # Install via Visual Studio or download from LLVM
  ```

### Dependency Management

#### CMake Package Management
```cmake
# Find required packages
find_package(GTest REQUIRED)

# Link libraries
target_link_libraries(social_graph_tests GTest::GTest GTest::Main)
```

#### Manual Dependency Installation
```bash
# Install Google Test manually
git clone https://github.com/google/googletest.git
cd googletest
mkdir build && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=/usr/local
make -j4
sudo make install
```

---

## Build Configuration

### CMake Options

#### Build Type
```bash
# Debug build (default)
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Release build
cmake .. -DCMAKE_BUILD_TYPE=Release

# RelWithDebInfo build
cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo

# MinSizeRel build
cmake .. -DCMAKE_BUILD_TYPE=MinSizeRel
```

#### Compiler Selection
```bash
# Specify compiler
cmake .. -DCMAKE_CXX_COMPILER=g++
cmake .. -DCMAKE_CXX_COMPILER=clang++
cmake .. -DCMAKE_CXX_COMPILER=cl

# Specify compiler version
cmake .. -DCMAKE_CXX_COMPILER=g++-9
cmake .. -DCMAKE_CXX_COMPILER=clang++-10
```

#### Installation Prefix
```bash
# Install to custom directory
cmake .. -DCMAKE_INSTALL_PREFIX=/usr/local
cmake .. -DCMAKE_INSTALL_PREFIX=/opt/social_graph
cmake .. -DCMAKE_INSTALL_PREFIX=$HOME/.local
```

### Compiler Flags

#### Debug Flags
```cmake
# Debug build flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -Wpedantic")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -fsanitize=address")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -fsanitize=undefined")
```

#### Release Flags
```cmake
# Release build flags
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -march=native")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -flto")
```

#### Custom Flags
```bash
# Add custom compiler flags
cmake .. -DCMAKE_CXX_FLAGS="-Wall -Wextra -Werror"

# Add custom definitions
cmake .. -DCMAKE_CXX_FLAGS="-DDEBUG_BUILD -DVERBOSE_LOGGING"
```

### Cross-Compilation

#### Linux to Windows
```bash
# Install MinGW-w64 cross-compiler
sudo apt install mingw-w64

# Configure for cross-compilation
cmake .. -DCMAKE_SYSTEM_NAME=Windows
cmake .. -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc
cmake .. -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++
```

#### Linux to macOS
```bash
# Install osxcross
git clone https://github.com/tpoechtrager/osxcross.git
cd osxcross
./build.sh

# Configure for cross-compilation
cmake .. -DCMAKE_SYSTEM_NAME=Darwin
cmake .. -DCMAKE_OSX_SYSROOT=/path/to/MacOSX.sdk
```

---

## Testing Installation

### Basic Functionality Test

#### Run Program
```bash
# Navigate to build directory
cd build

# Run program
./social_graph

# Expected output:
# 🌐 WELCOME TO SOCIAL NETWORK GRAPH SYSTEM 🌐
# [Welcome message and main menu]
```

#### Test Sample Data
1. **Start program**: `./social_graph`
2. **Initialize sample data**: Choose option 24
3. **View users**: Choose option 5
4. **View statistics**: Choose option 16
5. **Exit**: Choose option 0

### Unit Tests

#### Run All Tests
```bash
# Build tests
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug

# Run tests
./social_graph_tests

# Expected output:
# [==========] Running tests
# [----------] Global test environment set-up
# [----------] Running tests
# [----------] Global test environment tear-down
# [==========] All tests passed
```

#### Run Specific Tests
```bash
# Run specific test suite
./social_graph_tests --gtest_filter="CustomHashTableTest.*"

# Run with verbose output
./social_graph_tests --gtest_verbose

# Run with XML output
./social_graph_tests --gtest_output=xml:test_results.xml
```

### Performance Tests

#### Benchmark Tests
```bash
# Run performance benchmarks
./social_graph_tests --gtest_filter="*Performance*"

# Run with timing
time ./social_graph_tests --gtest_filter="*Performance*"
```

#### Memory Tests
```bash
# Run with Valgrind (Linux)
valgrind --leak-check=full ./social_graph_tests

# Run with AddressSanitizer
cmake .. -DCMAKE_CXX_FLAGS="-fsanitize=address"
cmake --build . --config Debug
./social_graph_tests
```

---

## Troubleshooting

### Common Issues

#### Build Errors

##### "CMake not found"
```bash
# Solution: Install CMake
# Ubuntu/Debian
sudo apt install cmake

# macOS
brew install cmake

# Windows
# Download from https://cmake.org/download/
```

##### "Compiler not found"
```bash
# Solution: Install C++ compiler
# Ubuntu/Debian
sudo apt install build-essential

# macOS
xcode-select --install

# Windows
# Install Visual Studio or MinGW-w64
```

##### "Permission denied"
```bash
# Solution: Make build script executable
chmod +x build.sh

# Or run manually
mkdir build && cd build
cmake .. && make
```

#### Runtime Errors

##### "Segmentation fault"
```bash
# Solution: Run with debugger
gdb ./social_graph
(gdb) run
(gdb) bt  # Show backtrace
(gdb) quit
```

##### "File not found"
```bash
# Solution: Check file paths
ls -la build/
# Ensure social_graph executable exists
```

##### "Library not found"
```bash
# Solution: Check library paths
ldd ./social_graph  # Linux
otool -L ./social_graph  # macOS
```

### Platform-Specific Issues

#### Windows Issues

##### "MSBuild not found"
```cmd
# Solution: Install Visual Studio Build Tools
# Download from https://visualstudio.microsoft.com/downloads/
# Install "Build Tools for Visual Studio 2022"
```

##### "Path too long"
```cmd
# Solution: Use shorter paths
# Move project to C:\dev\social_graph
# Or use subst command
subst X: C:\very\long\path\to\project
```

#### macOS Issues

##### "Command Line Tools not found"
```bash
# Solution: Install Xcode Command Line Tools
xcode-select --install
```

##### "Homebrew not found"
```bash
# Solution: Install Homebrew
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

#### Linux Issues

##### "Package not found"
```bash
# Solution: Update package list
sudo apt update  # Ubuntu/Debian
sudo yum update  # CentOS/RHEL
sudo pacman -Syu  # Arch Linux
```

##### "Permission denied"
```bash
# Solution: Check permissions
ls -la build.sh
chmod +x build.sh
```

### Debug Information

#### Enable Verbose Output
```bash
# CMake verbose output
cmake .. -DCMAKE_VERBOSE_MAKEFILE=ON

# Make verbose output
make VERBOSE=1

# Test verbose output
./social_graph_tests --gtest_verbose
```

#### Debug Build
```bash
# Create debug build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug

# Run with debugger
gdb ./social_graph
```

#### Log Files
```bash
# Check system logs
# Linux
journalctl -u social_graph

# macOS
log show --predicate 'process == "social_graph"'

# Windows
# Check Event Viewer
```

---

## Uninstallation

### Remove Application

#### Manual Removal
```bash
# Remove build directory
rm -rf build/

# Remove source code
rm -rf social_graph/

# Remove installed files (if installed)
sudo rm -rf /usr/local/bin/social_graph
sudo rm -rf /usr/local/share/social_graph
```

#### CMake Uninstall
```bash
# If installed via CMake
cd build
make uninstall

# Or manually remove installed files
sudo rm -rf /usr/local/bin/social_graph
sudo rm -rf /usr/local/share/social_graph
sudo rm -rf /usr/local/lib/social_graph
```

### Remove Dependencies

#### Optional Dependencies
```bash
# Remove Google Test (if installed)
sudo apt remove libgtest-dev  # Ubuntu/Debian
brew uninstall googletest     # macOS

# Remove Valgrind (if installed)
sudo apt remove valgrind      # Ubuntu/Debian
brew uninstall valgrind       # macOS
```

#### Keep Dependencies
```bash
# Keep development tools for other projects
# CMake, GCC, etc. are useful for other C++ projects
```

### Clean System

#### Remove Build Artifacts
```bash
# Remove all build artifacts
find . -name "*.o" -delete
find . -name "*.so" -delete
find . -name "*.a" -delete
find . -name "CMakeCache.txt" -delete
find . -name "CMakeFiles" -type d -exec rm -rf {} +
```

#### Reset Environment
```bash
# Remove from PATH (if added)
# Edit ~/.bashrc or ~/.zshrc
# Remove social_graph from PATH

# Remove environment variables
unset SOCIAL_GRAPH_HOME
unset SOCIAL_GRAPH_CONFIG
```

---

## 🎉 Installation Complete!

Congratulations! You have successfully installed the Social Network Graph System. Here's what you can do next:

### Next Steps
1. **Read the User Guide**: `docs/USER_GUIDE.md`
2. **Explore the API**: `docs/API_REFERENCE.md`
3. **Run the program**: `./social_graph`
4. **Initialize sample data**: Choose option 24
5. **Start exploring**: Try different menu options

### Getting Help
- **User Guide**: `docs/USER_GUIDE.md`
- **API Reference**: `docs/API_REFERENCE.md`
- **Developer Guide**: `docs/DEVELOPER_GUIDE.md`
- **Troubleshooting**: This document

### Support
- **Issues**: Report bugs and issues on the project repository
- **Documentation**: Check the `docs/` folder for detailed guides
- **Community**: Join discussions and ask questions

**Happy coding! 🚀**
