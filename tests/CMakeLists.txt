cmake_minimum_required(VERSION 3.10)

# Find required packages
find_package(GTest REQUIRED)

# Include directories
include_directories(../include)

# Source files for tests
set(TEST_SOURCES
    unit_tests.cpp
    ../src/data_structures/CustomHashTable.cpp
    ../src/data_structures/CircularQueue.cpp
    ../src/data_structures/MinHeap.cpp
    ../src/data_structures/MaxHeap.cpp
    ../src/data_structures/DoublyLinkedList.cpp
    ../src/data_structures/MemoryPool.cpp
    ../src/nodes/UserNode.cpp
    ../src/nodes/FriendNode.cpp
    ../src/nodes/NotificationNode.cpp
    ../src/SocialGraph.cpp
    ../src/SocialGraphUtils.cpp
)

# Create test executable
add_executable(social_graph_tests ${TEST_SOURCES})

# Link libraries
target_link_libraries(social_graph_tests GTest::GTest GTest::Main)

# Compiler flags
if(MSVC)
    target_compile_options(social_graph_tests PRIVATE /W4)
else()
    target_compile_options(social_graph_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Add test to CTest
add_test(NAME SocialGraphTests COMMAND social_graph_tests)
