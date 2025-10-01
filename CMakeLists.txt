cmake_minimum_required(VERSION 3.10)
project(SocialGraph)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/SocialGraph.cpp
    src/SocialGraphUtils.cpp
    src/data_structures/CustomHashTable.cpp
    src/data_structures/CircularQueue.cpp
    src/data_structures/MinHeap.cpp
    src/data_structures/MaxHeap.cpp
    src/data_structures/DoublyLinkedList.cpp
    src/data_structures/MemoryPool.cpp
    src/nodes/UserNode.cpp
    src/nodes/FriendNode.cpp
    src/nodes/NotificationNode.cpp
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
