# 👨‍💻 Developer Guide - Social Network Graph System

## Overview

This guide is designed for developers who want to understand, modify, or extend the Social Network Graph System. It provides detailed technical information about the codebase, architecture decisions, and development practices.

## 📋 Table of Contents

1. [Development Environment Setup](#development-environment-setup)
2. [Codebase Structure](#codebase-structure)
3. [Build System](#build-system)
4. [Code Style and Standards](#code-style-and-standards)
5. [Testing Framework](#testing-framework)
6. [Memory Management](#memory-management)
7. [Performance Considerations](#performance-considerations)
8. [Extension Points](#extension-points)
9. [Debugging Guide](#debugging-guide)
10. [Contributing Guidelines](#contributing-guidelines)

---

## Development Environment Setup

### Prerequisites

#### Required Software
- **C++17 Compiler**: GCC 7+, Clang 5+, or MSVC 2017+
- **CMake 3.10+**: For build system
- **Git**: For version control
- **Text Editor/IDE**: VS Code, CLion, or similar

#### Optional Tools
- **Google Test**: For unit testing
- **Valgrind**: For memory debugging (Linux)
- **AddressSanitizer**: For memory error detection
- **Clang-format**: For code formatting

### Environment Configuration

#### Linux/macOS Setup
```bash
# Install dependencies
sudo apt-get install build-essential cmake git
sudo apt-get install libgtest-dev  # For Ubuntu

# Clone and build
git clone <repository-url>
cd social_graph
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j4
```

#### Windows Setup
```cmd
# Install Visual Studio 2019 or later
# Install CMake
# Install Git

# Build
git clone <repository-url>
cd social_graph
mkdir build && cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Debug
```

### IDE Configuration

#### VS Code Setup
```json
// .vscode/settings.json
{
    "C_Cpp.default.configurationProvider": "ms-vscode.cmake-tools",
    "C_Cpp.default.compilerPath": "/usr/bin/g++",
    "C_Cpp.default.cStandard": "c17",
    "C_Cpp.default.cppStandard": "c++17",
    "files.associations": {
        "*.h": "cpp",
        "*.cpp": "cpp"
    }
}
```

#### CMake Configuration
```cmake
# CMakeLists.txt additions for development
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Debug flags
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-g -O0 -Wall -Wextra -Wpedantic)
    add_compile_options(-fsanitize=address -fsanitize=undefined)
endif()

# Release flags
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options(-O3 -DNDEBUG)
endif()
```

---

## Codebase Structure

### Directory Layout
```
social_graph/
├── include/                    # Header files
│   ├── data_structures/        # Data structure headers
│   ├── nodes/                  # Node class headers
│   ├── SocialGraph.h           # Main system header
│   └── SocialGraphUtils.h      # Utility functions header
├── src/                        # Source files
│   ├── data_structures/        # Data structure implementations
│   ├── nodes/                  # Node implementations
│   ├── SocialGraph.cpp         # Main system implementation
│   ├── SocialGraphUtils.cpp    # Utility implementations
│   └── main.cpp                # Application entry point
├── tests/                      # Test files
│   ├── unit_tests.cpp          # Unit tests
│   └── CMakeLists.txt          # Test build configuration
├── docs/                       # Documentation
│   ├── ARCHITECTURE.md         # System architecture
│   ├── API_REFERENCE.md        # API documentation
│   ├── DATA_STRUCTURES.md      # Data structure details
│   ├── ALGORITHMS.md           # Algorithm documentation
│   ├── USER_GUIDE.md           # User guide
│   └── DEVELOPER_GUIDE.md      # This file
├── CMakeLists.txt              # Main build configuration
├── build.sh                    # Linux/Mac build script
├── build.bat                   # Windows build script
└── README.md                   # Project overview
```

### File Naming Conventions

#### Headers (.h files)
- **PascalCase**: `CustomHashTable.h`
- **Descriptive**: Clear purpose from filename
- **Consistent**: All data structures follow same pattern

#### Source Files (.cpp files)
- **Match headers**: `CustomHashTable.cpp`
- **Lowercase**: `main.cpp`, `unit_tests.cpp`
- **Descriptive**: Clear purpose from filename

#### Documentation (.md files)
- **UPPERCASE**: `API_REFERENCE.md`
- **Descriptive**: Clear content from filename
- **Organized**: Grouped by purpose

### Code Organization Principles

#### 1. **Separation of Concerns**
- **Headers**: Interface definitions only
- **Source**: Implementation details
- **Tests**: Verification code
- **Docs**: Documentation and guides

#### 2. **Modular Design**
- Each data structure is independent
- Clear interfaces between modules
- Minimal coupling between components

#### 3. **Consistent Structure**
- All classes follow same pattern
- Standardized method organization
- Uniform documentation style

---

## Build System

### CMake Configuration

#### Main CMakeLists.txt
```cmake
cmake_minimum_required(VERSION 3.10)
project(SocialGraph)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/SocialGraph.cpp
    src/SocialGraphUtils.cpp
    # ... other source files
)

# Create executable
add_executable(social_graph ${SOURCES})

# Compiler flags
if(MSVC)
    target_compile_options(social_graph PRIVATE /W4)
else()
    target_compile_options(social_graph PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Enable testing
enable_testing()
add_subdirectory(tests)
```

#### Test CMakeLists.txt
```cmake
# Find required packages
find_package(GTest REQUIRED)

# Include directories
include_directories(../include)

# Source files for tests
set(TEST_SOURCES
    unit_tests.cpp
    # ... include all source files
)

# Create test executable
add_executable(social_graph_tests ${TEST_SOURCES})

# Link libraries
target_link_libraries(social_graph_tests GTest::GTest GTest::Main)
```

### Build Commands

#### Development Build
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j4
```

#### Release Build
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4
```

#### Test Build
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j4
make test
```

### Build Scripts

#### Linux/Mac (build.sh)
```bash
#!/bin/bash
echo "🌐 Building Social Network Graph System..."

mkdir -p build
cd build

echo "📋 Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

echo "🔨 Building project..."
cmake --build . --config Release

if [ $? -eq 0 ]; then
    echo "✅ Build successful!"
else
    echo "❌ Build failed!"
    exit 1
fi
```

#### Windows (build.bat)
```batch
@echo off
echo 🌐 Building Social Network Graph System...

if not exist build mkdir build
cd build

echo 📋 Configuring with CMake...
cmake .. -G "Visual Studio 16 2019" -A x64

echo 🔨 Building project...
cmake --build . --config Release

if %ERRORLEVEL% EQU 0 (
    echo ✅ Build successful!
) else (
    echo ❌ Build failed!
    exit /b 1
)
```

---

## Code Style and Standards

### Naming Conventions

#### Classes and Structs
```cpp
// PascalCase for class names
class CustomHashTable {
    // ...
};

struct HashNode {
    // ...
};
```

#### Functions and Methods
```cpp
// camelCase for function names
void insert(const K& key, const V& value);
bool search(const K& key, V& value) const;
size_t getSize() const;
```

#### Variables
```cpp
// camelCase for variable names
std::string userId;
int friendCount;
bool isActive;
```

#### Constants
```cpp
// UPPER_CASE for constants
static constexpr double LOAD_FACTOR = 0.75;
static constexpr size_t DEFAULT_CAPACITY = 16;
```

#### Private Members
```cpp
// m_ prefix for private members (optional)
private:
    std::vector<T> m_heap;
    size_t m_size;
```

### Code Formatting

#### Indentation
- **4 spaces** per indentation level
- **No tabs** (use spaces only)
- **Consistent alignment**

#### Braces
```cpp
// Opening brace on same line
if (condition) {
    // code
}

// Opening brace on new line for functions
void functionName()
{
    // code
}
```

#### Line Length
- **Maximum 100 characters** per line
- **Break long lines** at logical points
- **Align continuation lines**

#### Spacing
```cpp
// Space around operators
int result = a + b * c;

// Space after commas
function(param1, param2, param3);

// Space after control keywords
if (condition) {
    // code
}

// No space before semicolons
int value = 42;
```

### Documentation Standards

#### Header Documentation
```cpp
/**
 * @brief Brief description of the class/function
 * @details Detailed description if needed
 * @tparam T Template parameter description
 * @param param Parameter description
 * @return Return value description
 * @throws ExceptionType When this exception is thrown
 * @note Additional notes
 * @warning Important warnings
 * @example
 *   // Usage example
 *   ClassName instance;
 *   instance.method();
 */
```

#### Inline Documentation
```cpp
// Single line comment for simple explanations
int value = 42; // Initialize with default value

/*
 * Multi-line comment for complex explanations
 * that require more detail
 */
```

### Error Handling

#### Exception Usage
```cpp
// Throw exceptions for unrecoverable errors
if (heap.empty()) {
    throw std::runtime_error("Heap is empty");
}

// Use return values for recoverable errors
bool insert(const T& value) {
    if (isFull()) {
        return false; // Recoverable error
    }
    // ... implementation
    return true;
}
```

#### Input Validation
```cpp
// Validate inputs at function boundaries
void setAge(int age) {
    if (age < 0 || age > 150) {
        throw std::invalid_argument("Invalid age: " + std::to_string(age));
    }
    this->age = age;
}
```

---

## Testing Framework

### Google Test Integration

#### Test Structure
```cpp
#include <gtest/gtest.h>
#include "../include/data_structures/CustomHashTable.h"

class CustomHashTableTest : public ::testing::Test {
protected:
    void SetUp() override {
        hashTable = new CustomHashTable<std::string, int>(10);
    }
    
    void TearDown() override {
        delete hashTable;
    }
    
    CustomHashTable<std::string, int>* hashTable;
};

TEST_F(CustomHashTableTest, InsertAndSearch) {
    hashTable->insert("key1", 100);
    hashTable->insert("key2", 200);
    
    int value;
    EXPECT_TRUE(hashTable->search("key1", value));
    EXPECT_EQ(value, 100);
}
```

#### Test Categories

##### Unit Tests
- **Individual methods**: Test each method in isolation
- **Edge cases**: Test boundary conditions
- **Error conditions**: Test exception scenarios

##### Integration Tests
- **Component interaction**: Test how components work together
- **End-to-end workflows**: Test complete user scenarios
- **Data flow**: Test data passing between components

##### Performance Tests
- **Large datasets**: Test with realistic data sizes
- **Stress testing**: Test system limits
- **Memory usage**: Monitor memory consumption

### Running Tests

#### Command Line
```bash
# Run all tests
./social_graph_tests

# Run specific test
./social_graph_tests --gtest_filter="CustomHashTableTest.*"

# Run with verbose output
./social_graph_tests --gtest_verbose

# Run with XML output
./social_graph_tests --gtest_output=xml:test_results.xml
```

#### CMake Integration
```bash
# Run tests through CMake
make test

# Run tests with CTest
ctest --verbose
```

### Test Coverage

#### Coverage Analysis
```bash
# Build with coverage flags
cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="--coverage"
make

# Run tests
./social_graph_tests

# Generate coverage report
gcov -r src/*.cpp
lcov --capture --directory . --output-file coverage.info
genhtml coverage.info --output-directory coverage_html
```

---

## Memory Management

### RAII Principles

#### Resource Acquisition
```cpp
class CustomHashTable {
private:
    std::vector<HashNode*> buckets;
    
public:
    CustomHashTable(size_t capacity) : buckets(capacity, nullptr) {
        // Resources acquired in constructor
    }
    
    ~CustomHashTable() {
        // Resources released in destructor
        for (auto* bucket : buckets) {
            while (bucket) {
                auto* next = bucket->next;
                delete bucket;
                bucket = next;
            }
        }
    }
};
```

#### Smart Pointers
```cpp
// Use unique_ptr for exclusive ownership
std::unique_ptr<UserNode> createUser(const std::string& id) {
    return std::make_unique<UserNode>(id, "Name", 25, "Location", "Bio");
}

// Use shared_ptr for shared ownership
std::shared_ptr<NotificationNode> createNotification(const std::string& id) {
    return std::make_shared<NotificationNode>(id, "user1", "message", 
                                             NotificationType::SYSTEM_MESSAGE);
}
```

### Memory Pool Implementation

#### Block Management
```cpp
template<typename T>
class MemoryPool {
private:
    struct Block {
        alignas(T) char data[sizeof(T)];
        Block* next;
    };
    
    Block* freeList;
    std::vector<std::unique_ptr<char[]>> chunks;
    
public:
    T* allocate() {
        if (freeList == nullptr) {
            allocateChunk();
        }
        
        Block* block = freeList;
        freeList = freeList->next;
        return reinterpret_cast<T*>(block->data);
    }
    
    void deallocate(T* ptr) {
        if (ptr == nullptr) return;
        
        Block* block = reinterpret_cast<Block*>(ptr);
        block->next = freeList;
        freeList = block;
    }
};
```

### Memory Debugging

#### Valgrind (Linux)
```bash
# Run with Valgrind
valgrind --leak-check=full --show-leak-kinds=all ./social_graph

# Run tests with Valgrind
valgrind --leak-check=full ./social_graph_tests
```

#### AddressSanitizer
```bash
# Build with AddressSanitizer
cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address"
make

# Run with AddressSanitizer
./social_graph
```

---

## Performance Considerations

### Time Complexity Analysis

#### Data Structure Operations
| Structure | Insert | Delete | Search | Space |
|-----------|--------|--------|--------|-------|
| HashTable | O(1) | O(1) | O(1) | O(n) |
| CircularQueue | O(1) | O(1) | O(1) | O(n) |
| MinHeap | O(log n) | O(log n) | O(1) | O(n) |
| DoublyLinkedList | O(1) | O(n) | O(n) | O(n) |

#### Algorithm Complexity
| Algorithm | Time | Space | Notes |
|-----------|------|-------|-------|
| BFS Shortest Path | O(V + E) | O(V) | Optimal for unweighted |
| DFS Connectivity | O(V + E) | O(V) | Recursive stack |
| Connected Components | O(V + E) | O(V) | Multiple DFS calls |
| Clustering Coefficient | O(k²) | O(1) | k = friend count |

### Optimization Strategies

#### Compiler Optimizations
```cmake
# Release build optimizations
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -march=native")

# Debug build optimizations
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra")
```

#### Code Optimizations
```cpp
// Use const references for large objects
void processUser(const UserNode& user) {
    // Avoid copying large objects
}

// Use move semantics where appropriate
std::vector<std::string> getFriends() && {
    return std::move(friends); // Move instead of copy
}

// Reserve space for known sizes
std::vector<std::string> friends;
friends.reserve(100); // Avoid reallocations
```

#### Memory Optimizations
```cpp
// Use memory pool for frequent allocations
MemoryPool<UserNode> userPool(1000);

// Use contiguous memory layouts
std::vector<UserNode> users; // Better than std::list
```

### Profiling

#### Performance Profiling
```bash
# Build with profiling flags
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-pg"
make

# Run and generate profile
./social_graph
gprof social_graph gmon.out > profile.txt
```

#### Memory Profiling
```bash
# Use Valgrind for memory profiling
valgrind --tool=massif ./social_graph
ms_print massif.out.* > memory_profile.txt
```

---

## Extension Points

### Adding New Data Structures

#### 1. Create Header File
```cpp
// include/data_structures/NewStructure.h
#ifndef NEWSTRUCTURE_H
#define NEWSTRUCTURE_H

template<typename T>
class NewStructure {
private:
    // Private members
public:
    // Public interface
    NewStructure();
    ~NewStructure();
    void insert(const T& value);
    bool remove(const T& value);
    // ... other methods
};

#endif // NEWSTRUCTURE_H
```

#### 2. Create Implementation File
```cpp
// src/data_structures/NewStructure.cpp
#include "../../include/data_structures/NewStructure.h"

template<typename T>
NewStructure<T>::NewStructure() {
    // Implementation
}

// ... other method implementations

// Explicit template instantiations
template class NewStructure<int>;
template class NewStructure<std::string>;
```

#### 3. Update Build System
```cmake
# Add to CMakeLists.txt
set(SOURCES
    # ... existing sources
    src/data_structures/NewStructure.cpp
)
```

### Adding New Algorithms

#### 1. Add to SocialGraph Class
```cpp
// include/SocialGraph.h
class SocialGraph {
public:
    // ... existing methods
    std::vector<std::string> newAlgorithm(const std::string& userId) const;
};
```

#### 2. Implement Algorithm
```cpp
// src/SocialGraph.cpp
std::vector<std::string> SocialGraph::newAlgorithm(const std::string& userId) const {
    // Algorithm implementation
    std::vector<std::string> result;
    // ... algorithm logic
    return result;
}
```

#### 3. Add UI Integration
```cpp
// src/main.cpp
case 28: // New menu option
    handleNewAlgorithm(socialGraph);
    break;

void handleNewAlgorithm(SocialGraph& socialGraph) {
    // UI implementation
}
```

### Adding New Node Types

#### 1. Create Node Class
```cpp
// include/nodes/NewNode.h
#ifndef NEWNODE_H
#define NEWNODE_H

class NewNode {
private:
    // Node-specific members
public:
    NewNode();
    ~NewNode();
    // ... node methods
};

#endif // NEWNODE_H
```

#### 2. Implement Node
```cpp
// src/nodes/NewNode.cpp
#include "../include/nodes/NewNode.h"

NewNode::NewNode() {
    // Implementation
}

// ... other method implementations
```

---

## Debugging Guide

### Debug Build Configuration

#### CMake Debug Setup
```cmake
# Debug build with symbols
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -Wpedantic")

# Add debug information
add_compile_definitions(DEBUG_BUILD)
```

#### GDB Usage
```bash
# Compile with debug symbols
cmake .. -DCMAKE_BUILD_TYPE=Debug
make

# Run with GDB
gdb ./social_graph

# GDB commands
(gdb) break main
(gdb) run
(gdb) next
(gdb) step
(gdb) print variable_name
(gdb) backtrace
(gdb) quit
```

### Common Debugging Scenarios

#### Memory Leaks
```bash
# Use Valgrind
valgrind --leak-check=full --show-leak-kinds=all ./social_graph

# Use AddressSanitizer
cmake .. -DCMAKE_CXX_FLAGS="-fsanitize=address"
make
./social_graph
```

#### Segmentation Faults
```bash
# Get core dump
ulimit -c unlimited
./social_graph
gdb ./social_graph core

# Use GDB to analyze
(gdb) bt
(gdb) info registers
(gdb) x/10x $rsp
```

#### Infinite Loops
```bash
# Use GDB to interrupt
gdb ./social_graph
(gdb) run
# Press Ctrl+C to interrupt
(gdb) bt
(gdb) info threads
```

### Debugging Tools

#### Static Analysis
```bash
# Use Clang Static Analyzer
clang++ --analyze src/*.cpp

# Use Cppcheck
cppcheck --enable=all --inconclusive src/
```

#### Dynamic Analysis
```bash
# Use Valgrind
valgrind --tool=memcheck ./social_graph
valgrind --tool=helgrind ./social_graph  # Thread errors
valgrind --tool=drd ./social_graph       # Thread errors
```

---

## Contributing Guidelines

### Code Contribution Process

#### 1. **Fork and Clone**
```bash
git clone <your-fork-url>
cd social_graph
git remote add upstream <original-repo-url>
```

#### 2. **Create Feature Branch**
```bash
git checkout -b feature/new-feature
```

#### 3. **Make Changes**
- Follow coding standards
- Add tests for new functionality
- Update documentation
- Ensure all tests pass

#### 4. **Commit Changes**
```bash
git add .
git commit -m "Add new feature: brief description"
```

#### 5. **Push and Create PR**
```bash
git push origin feature/new-feature
# Create pull request on GitHub
```

### Code Review Process

#### Review Checklist
- [ ] Code follows style guidelines
- [ ] Tests are included and passing
- [ ] Documentation is updated
- [ ] No memory leaks or errors
- [ ] Performance is acceptable
- [ ] Error handling is appropriate

#### Review Guidelines
- **Be constructive**: Provide helpful feedback
- **Be specific**: Point to exact lines and issues
- **Be respectful**: Maintain professional tone
- **Be thorough**: Check all aspects of the code

### Documentation Requirements

#### Code Documentation
- **Header comments**: Document all public interfaces
- **Inline comments**: Explain complex logic
- **README updates**: Update project documentation
- **API documentation**: Update API reference

#### Test Documentation
- **Test descriptions**: Clear test purpose
- **Test data**: Explain test inputs and expected outputs
- **Edge cases**: Document boundary conditions
- **Performance tests**: Document performance expectations

This comprehensive developer guide provides the foundation for understanding, maintaining, and extending the Social Network Graph System. Follow these guidelines to ensure code quality, maintainability, and successful collaboration.
