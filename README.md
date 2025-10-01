# 🌐 Social Network Graph System

A comprehensive C++ implementation demonstrating mastery of ALL fundamental data structures through a practical social network application.

## 🎯 Project Overview

This project showcases professional C++ programming skills by implementing a complete social network system that utilizes every major data structure in meaningful, real-world contexts. It's designed as a showcase project that demonstrates both theoretical understanding and practical application of data structures.

## 🏗️ Data Structures Implemented

### Core Data Structures (Custom Implementations)

| Data Structure | Implementation | Purpose | Key Features |
|----------------|----------------|---------|--------------|
| **Custom Hash Table** | `CustomHashTable.h/cpp` | User lookup & authentication | Chaining collision resolution, rehashing, O(1) operations |
| **Circular Queue** | `CircularQueue.h/cpp` | Notification system | Fixed-size buffer, efficient enqueue/dequeue |
| **Min Heap** | `MinHeap.h/cpp` | Least active users | Complete binary tree, heapify operations |
| **Max Heap** | `MaxHeap.h/cpp` | Most popular users | Priority-based ranking, efficient extraction |
| **Doubly Linked List** | `DoublyLinkedList.h/cpp` | Friend requests | Bidirectional traversal, efficient insertion/deletion |
| **Memory Pool** | `MemoryPool.h/cpp` | Node allocation | Efficient memory management, reduced fragmentation |

### Supporting Data Structures

| Data Structure | Usage | Purpose |
|----------------|-------|---------|
| **Singly Linked List** | Adjacency list for friend connections | Graph representation |
| **Stack** | Undo/Redo functionality | Action history management |
| **Queue** | BFS for shortest path finding | Graph traversal algorithms |
| **Vector** | Dynamic arrays for results | Path storage, data collections |

## 🚀 Features

### 👤 User Management
- **CRUD Operations**: Add, remove, update, and view users
- **Profile Management**: Name, age, location, bio, profile picture
- **Activity Tracking**: Last activity time, activity score
- **Account Status**: Active/inactive user management

### 🤝 Social Features
- **Friend Management**: Add/remove bidirectional friendships
- **Friend Requests**: Send, accept, and reject friend requests
- **Mutual Friends**: Find common connections between users
- **Friend Suggestions**: AI-powered recommendations based on mutual connections

### 🔍 Graph Algorithms
- **Shortest Path**: BFS-based path finding between users
- **Connectivity Check**: Determine if users are connected
- **Connected Components**: Find all connected subgraphs
- **Cycle Detection**: Identify cycles in friend networks
- **Clustering Coefficient**: Measure network density

### 📊 Analytics & Insights
- **Most Popular Users**: Max-heap based ranking by friend count
- **Least Active Users**: Min-heap based activity tracking
- **Network Statistics**: Average degree, total connections
- **Clustering Analysis**: Measure how connected friends are

### 📧 Notification System
- **Real-time Notifications**: Friend requests, profile updates
- **Priority Levels**: High, medium, low priority notifications
- **Circular Queue**: Efficient notification delivery
- **Notification History**: Track all user notifications

### ⚡ Advanced Features
- **Undo/Redo System**: Stack-based action history
- **Memory Management**: Custom memory pool allocator
- **Input Validation**: Comprehensive data validation
- **Error Handling**: Robust exception handling
- **Professional UI**: Beautiful console interface with emojis

## 🏛️ Project Structure

```
social_graph/
├── include/
│   ├── data_structures/
│   │   ├── CustomHashTable.h      # Custom hash table implementation
│   │   ├── CircularQueue.h        # Circular queue for notifications
│   │   ├── MinHeap.h              # Min-heap for least active users
│   │   ├── MaxHeap.h              # Max-heap for popular users
│   │   ├── DoublyLinkedList.h     # Doubly linked list for requests
│   │   └── MemoryPool.h           # Memory pool allocator
│   ├── nodes/
│   │   ├── UserNode.h             # User profile node
│   │   ├── FriendNode.h           # Friendship connection node
│   │   └── NotificationNode.h     # Notification node
│   ├── SocialGraph.h              # Main social graph class
│   └── SocialGraphUtils.h         # Utility functions
├── src/
│   ├── data_structures/           # Implementation files
│   ├── nodes/                     # Node implementations
│   ├── SocialGraph.cpp            # Main graph implementation
│   ├── SocialGraphUtils.cpp       # Utility implementations
│   └── main.cpp                   # Main program entry point
├── tests/
│   ├── unit_tests.cpp             # Comprehensive unit tests
│   └── CMakeLists.txt             # Test build configuration
├── CMakeLists.txt                 # Main build configuration
└── README.md                      # This documentation
```

## 🛠️ Building and Running

### Prerequisites
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.10 or higher
- Google Test (for unit tests)

### Build Instructions

```bash
# Clone or download the project
cd social_graph

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build the project
cmake --build .

# Run the main program
./social_graph

# Run unit tests (optional)
./social_graph_tests
```

### Windows (Visual Studio)
```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
.\Release\social_graph.exe
```

## 🎮 Usage

### Getting Started
1. Run the program: `./social_graph`
2. Choose option 24 to initialize sample data
3. Explore the various features through the interactive menu

### Sample Workflow
1. **Initialize Data**: Use option 24 to load sample users and connections
2. **View Users**: Use option 5 to see all users in the system
3. **Add Friends**: Use option 6 to create friendships
4. **Find Paths**: Use option 13 to find shortest paths between users
5. **View Analytics**: Use option 16 to see network statistics
6. **Send Requests**: Use option 8 to send friend requests

### Menu Options

#### User Management (1-5)
- Add, remove, update, and view users
- List all users in the system

#### Friend Management (6-12)
- Add/remove friendships
- Send/accept/reject friend requests
- View friends and mutual connections

#### Graph Algorithms (13-15)
- Find shortest paths between users
- Check if users are connected
- Get friend suggestions

#### Analytics (16-19)
- View comprehensive network statistics
- See most popular and least active users
- Calculate clustering coefficients

#### Notifications (20-21)
- View user notifications
- Process notification queue

#### Actions (22-25)
- Undo/redo last actions
- Initialize sample data
- Clear all data

## 🧪 Testing

The project includes comprehensive unit tests covering all data structures and functionality:

```bash
# Run all tests
./social_graph_tests

# Run with verbose output
./social_graph_tests --gtest_verbose
```

### Test Coverage
- ✅ Custom Hash Table operations
- ✅ Circular Queue functionality
- ✅ Min/Max Heap operations
- ✅ Doubly Linked List operations
- ✅ Memory Pool allocation
- ✅ User Node management
- ✅ Social Graph integration
- ✅ Performance with large datasets

## 📊 Performance Characteristics

| Operation | Time Complexity | Space Complexity | Notes |
|-----------|----------------|------------------|-------|
| User Lookup | O(1) average | O(n) | Hash table with chaining |
| Add Friend | O(1) | O(1) | Direct adjacency list insertion |
| Find Path | O(V + E) | O(V) | BFS traversal |
| Heap Operations | O(log n) | O(n) | Min/Max heap operations |
| Queue Operations | O(1) | O(n) | Circular queue |
| List Operations | O(1) | O(n) | Doubly linked list |

## 🎓 Learning Objectives

This project demonstrates:

### Data Structure Mastery
- **Custom Implementations**: Every data structure is implemented from scratch
- **Real-world Applications**: Practical use cases for each structure
- **Performance Analysis**: Understanding of time/space complexity
- **Memory Management**: RAII principles and efficient allocation

### Software Engineering
- **Professional Structure**: Clean separation of concerns
- **Documentation**: Comprehensive code documentation
- **Testing**: Thorough unit test coverage
- **Error Handling**: Robust exception management
- **Code Quality**: Production-ready standards

### Algorithm Design
- **Graph Algorithms**: BFS, DFS, shortest path
- **Sorting**: Heap-based sorting and ranking
- **Searching**: Hash-based and tree-based searching
- **Optimization**: Memory and performance optimization

## 🔧 Technical Highlights

### Memory Safety
- RAII (Resource Acquisition Is Initialization)
- Smart pointers where appropriate
- Proper destructor implementations
- No memory leaks or dangling pointers

### Code Quality
- Zero external dependencies (except testing)
- Comprehensive error handling
- Input validation and sanitization
- Professional documentation style

### Performance
- Efficient algorithms and data structures
- Memory pool for reduced allocation overhead
- Optimized hash functions
- Cache-friendly data layouts

## 🌟 Key Achievements

1. **Complete Data Structure Implementation**: Every required structure implemented from scratch
2. **Real-world Application**: Practical social network with meaningful features
3. **Professional Quality**: Production-ready code with proper documentation
4. **Comprehensive Testing**: Full test coverage for all functionality
5. **Educational Value**: Clear demonstration of data structure concepts
6. **Performance Focus**: Optimized for both time and space efficiency

## 🤝 Contributing

This project serves as a comprehensive demonstration of data structure mastery. While it's designed as a showcase project, suggestions for improvements are welcome:

1. Fork the repository
2. Create a feature branch
3. Make your improvements
4. Add tests for new functionality
5. Submit a pull request

## 📄 License

This project is created for educational purposes to demonstrate mastery of fundamental data structures in C++. Feel free to use it as a learning resource or reference for your own projects.

## 🙏 Acknowledgments

This project represents a comprehensive understanding of:
- Data Structures and Algorithms
- C++ Programming Best Practices
- Software Engineering Principles
- Memory Management Techniques
- Graph Theory Applications

---

**🎉 Thank you for exploring this comprehensive Social Network Graph System!**

This project demonstrates that with proper understanding of data structures and good software engineering practices, complex real-world applications can be built efficiently and elegantly in C++.
