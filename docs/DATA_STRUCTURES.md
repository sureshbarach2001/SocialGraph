# 🏗️ Data Structures Implementation Guide

## Overview

This document provides detailed technical documentation for all custom data structures implemented in the Social Network Graph System. Each structure is designed with specific performance characteristics and use cases in mind.

## 📋 Table of Contents

1. [CustomHashTable](#customhashtable)
2. [CircularQueue](#circularqueue)
3. [MinHeap](#minheap)
4. [MaxHeap](#maxheap)
5. [DoublyLinkedList](#doublylinkedlist)
6. [MemoryPool](#memorypool)
7. [Performance Analysis](#performance-analysis)
8. [Implementation Details](#implementation-details)

---

## CustomHashTable

### Purpose
A custom hash table implementation with chaining collision resolution, used for O(1) user lookup and authentication.

### Design Decisions

#### Hash Function
```cpp
size_t hashFunction(const K& key) const {
    std::hash<K> hasher;
    return hasher(key) % capacity;
}
```
- Uses C++ standard library hash function
- Modulo operation for bucket distribution
- Specialized implementations for string keys

#### Collision Resolution
- **Chaining**: Each bucket contains a linked list of key-value pairs
- **Load Factor**: Automatic rehashing when load factor exceeds 0.75
- **Dynamic Resizing**: Doubles capacity when rehashing occurs

#### Node Structure
```cpp
struct HashNode {
    K key;
    V value;
    HashNode* next;
    HashNode(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
};
```

### Time Complexity Analysis

| Operation | Average Case | Worst Case | Space |
|-----------|--------------|------------|-------|
| Insert | O(1) | O(n) | O(1) |
| Search | O(1) | O(n) | O(1) |
| Delete | O(1) | O(n) | O(1) |
| Rehash | O(n) | O(n) | O(n) |

### Memory Layout
```
Bucket 0: [key1,val1] -> [key2,val2] -> nullptr
Bucket 1: [key3,val3] -> nullptr
Bucket 2: nullptr
...
Bucket n: [key4,val4] -> nullptr
```

### Usage in Social Network
- **User Lookup**: O(1) user authentication
- **Session Management**: Store user sessions
- **Profile Caching**: Cache frequently accessed profiles

---

## CircularQueue

### Purpose
A fixed-size circular queue implementation for efficient notification delivery and message passing.

### Design Decisions

#### Buffer Management
```cpp
T* buffer;           // Fixed-size array
size_t front;        // Front index
size_t rear;         // Rear index
size_t capacity;     // Maximum capacity
size_t count;        // Current element count
```

#### Circular Logic
```cpp
bool enqueue(const T& item) {
    if (isFull()) return false;
    buffer[rear] = item;
    rear = (rear + 1) % capacity;
    count++;
    return true;
}
```

### Time Complexity Analysis

| Operation | Time Complexity | Space |
|-----------|----------------|-------|
| Enqueue | O(1) | O(1) |
| Dequeue | O(1) | O(1) |
| Peek | O(1) | O(1) |
| IsEmpty | O(1) | O(1) |
| IsFull | O(1) | O(1) |

### Memory Layout
```
[0] [1] [2] [3] [4] [5] [6] [7] [8] [9]
 ^                    ^
front                rear
```

### Advantages
- **Fixed Memory Usage**: Predictable memory consumption
- **Cache Efficiency**: Contiguous memory layout
- **No Dynamic Allocation**: No heap allocation during operations
- **Thread Safety**: Can be made thread-safe with minimal changes

### Usage in Social Network
- **Notification Queue**: Store pending notifications
- **Message Passing**: Inter-component communication
- **Event Buffering**: Buffer events for processing

---

## MinHeap

### Purpose
A min-heap implementation for finding least active users and maintaining priority queues.

### Design Decisions

#### Array-Based Implementation
```cpp
std::vector<T> heap;
```
- Uses vector for dynamic sizing
- Index-based parent-child relationships
- In-place heap operations

#### Heap Property Maintenance
```cpp
void heapifyUp(size_t index) {
    if (index == 0) return;
    size_t parentIndex = parent(index);
    if (heap[index] < heap[parentIndex]) {
        std::swap(heap[index], heap[parentIndex]);
        heapifyUp(parentIndex);
    }
}
```

#### Parent-Child Relationships
```cpp
size_t parent(size_t index) const { return (index - 1) / 2; }
size_t leftChild(size_t index) const { return 2 * index + 1; }
size_t rightChild(size_t index) const { return 2 * index + 2; }
```

### Time Complexity Analysis

| Operation | Time Complexity | Space |
|-----------|----------------|-------|
| Insert | O(log n) | O(1) |
| ExtractMin | O(log n) | O(1) |
| Peek | O(1) | O(1) |
| Build Heap | O(n) | O(1) |

### Memory Layout
```
        [1]
       /   \
    [2]     [3]
   / \     / \
 [4] [5] [6] [7]
```

### Heap Operations

#### Insertion
1. Add element to end of array
2. Heapify up to maintain heap property
3. Time: O(log n)

#### Extraction
1. Remove root element
2. Move last element to root
3. Heapify down to maintain heap property
4. Time: O(log n)

### Usage in Social Network
- **Least Active Users**: Maintain users by activity score
- **Priority Scheduling**: Process low-priority tasks
- **Resource Management**: Allocate resources to least active users

---

## MaxHeap

### Purpose
A max-heap implementation for finding most popular users and maintaining priority queues.

### Design Decisions
Similar to MinHeap but with reversed comparison logic:

```cpp
void heapifyUp(size_t index) {
    if (index == 0) return;
    size_t parentIndex = parent(index);
    if (heap[index] > heap[parentIndex]) {  // Note: > instead of <
        std::swap(heap[index], heap[parentIndex]);
        heapifyUp(parentIndex);
    }
}
```

### Time Complexity Analysis
Identical to MinHeap:

| Operation | Time Complexity | Space |
|-----------|----------------|-------|
| Insert | O(log n) | O(1) |
| ExtractMax | O(log n) | O(1) |
| Peek | O(1) | O(1) |
| Build Heap | O(n) | O(1) |

### Usage in Social Network
- **Most Popular Users**: Rank users by friend count
- **Trending Content**: Prioritize popular content
- **Load Balancing**: Route requests to most capable servers

---

## DoublyLinkedList

### Purpose
A doubly linked list implementation for friend requests and bidirectional data management.

### Design Decisions

#### Node Structure
```cpp
struct Node {
    T data;
    Node* next;
    Node* prev;
    Node(const T& d) : data(d), next(nullptr), prev(nullptr) {}
};
```

#### Bidirectional Traversal
- Forward traversal: `current = current->next`
- Backward traversal: `current = current->prev`
- Efficient insertion/deletion at both ends

#### Head and Tail Pointers
```cpp
Node* head;  // Points to first node
Node* tail;  // Points to last node
size_t size; // Current element count
```

### Time Complexity Analysis

| Operation | Time Complexity | Space |
|-----------|----------------|-------|
| PushFront | O(1) | O(1) |
| PushBack | O(1) | O(1) |
| PopFront | O(1) | O(1) |
| PopBack | O(1) | O(1) |
| Remove | O(n) | O(1) |
| Contains | O(n) | O(1) |
| Get | O(n) | O(1) |

### Memory Layout
```
head -> [prev|data|next] <-> [prev|data|next] <-> [prev|data|next] <- tail
         ^                    ^                    ^
       node1                node2                node3
```

### Advantages
- **Bidirectional Traversal**: Efficient forward and backward iteration
- **O(1) End Operations**: Fast insertion/deletion at both ends
- **Dynamic Sizing**: Grows and shrinks as needed
- **Memory Efficiency**: Only stores necessary pointers

### Usage in Social Network
- **Friend Requests**: Maintain pending requests with bidirectional access
- **User History**: Track user actions in chronological order
- **Navigation**: Implement back/forward navigation in UI

---

## MemoryPool

### Purpose
A custom memory pool allocator for efficient node allocation and reduced memory fragmentation.

### Design Decisions

#### Block Structure
```cpp
struct Block {
    alignas(T) char data[sizeof(T)];
    Block* next;
};
```
- Aligned memory blocks for type T
- Linked list of free blocks
- No dynamic allocation during runtime

#### Chunk Management
```cpp
std::vector<std::unique_ptr<char[]>> chunks;
Block* freeList;
size_t blockSize;
size_t chunkSize;
```

#### Allocation Strategy
1. Check free list for available blocks
2. If empty, allocate new chunk
3. Return block from free list
4. Time: O(1)

### Time Complexity Analysis

| Operation | Time Complexity | Space |
|-----------|----------------|-------|
| Allocate | O(1) | O(1) |
| Deallocate | O(1) | O(1) |
| Chunk Allocation | O(n) | O(n) |

### Memory Layout
```
Chunk 1: [Block1] -> [Block2] -> [Block3] -> nullptr
Chunk 2: [Block4] -> [Block5] -> [Block6] -> nullptr
         ^
       freeList
```

### Advantages
- **Reduced Fragmentation**: Pre-allocated blocks prevent fragmentation
- **Cache Efficiency**: Contiguous memory layout improves cache performance
- **Fast Allocation**: O(1) allocation and deallocation
- **Memory Predictability**: Fixed memory usage patterns

### Usage in Social Network
- **Node Allocation**: Efficient allocation of graph nodes
- **Temporary Objects**: Fast allocation of temporary data structures
- **High-Frequency Operations**: Optimize frequently called operations

---

## Performance Analysis

### Comparative Analysis

| Data Structure | Insert | Delete | Search | Space | Use Case |
|----------------|--------|--------|--------|-------|----------|
| CustomHashTable | O(1) | O(1) | O(1) | O(n) | User lookup |
| CircularQueue | O(1) | O(1) | O(1) | O(n) | Notifications |
| MinHeap | O(log n) | O(log n) | O(1) | O(n) | Priority queue |
| MaxHeap | O(log n) | O(log n) | O(1) | O(n) | Ranking |
| DoublyLinkedList | O(1) | O(n) | O(n) | O(n) | Requests |
| MemoryPool | O(1) | O(1) | N/A | O(n) | Allocation |

### Memory Usage Patterns

#### Hash Table
- **Load Factor**: 0.75 (optimal balance)
- **Memory Overhead**: ~25% for buckets and pointers
- **Fragmentation**: Low due to contiguous allocation

#### Circular Queue
- **Memory Usage**: Fixed size (no dynamic allocation)
- **Overhead**: Minimal (only metadata)
- **Fragmentation**: None (contiguous array)

#### Heaps
- **Memory Usage**: Dynamic (grows with data)
- **Overhead**: Minimal (only array storage)
- **Fragmentation**: Low (vector reallocation)

#### Doubly Linked List
- **Memory Usage**: Dynamic (grows with data)
- **Overhead**: 2 pointers per node
- **Fragmentation**: Medium (scattered allocation)

### Cache Performance

#### Cache-Friendly Structures
1. **CircularQueue**: Contiguous array, excellent cache performance
2. **Heaps**: Array-based, good cache performance
3. **HashTable**: Depends on collision resolution

#### Cache-Unfriendly Structures
1. **DoublyLinkedList**: Scattered memory, poor cache performance
2. **MemoryPool**: Depends on allocation pattern

---

## Implementation Details

### Template Specialization

#### String Hash Function
```cpp
template<>
size_t CustomHashTable<std::string, std::string>::hashFunction(const std::string& key) const {
    std::hash<std::string> hasher;
    return hasher(key) % capacity;
}
```

#### Type-Specific Optimizations
- Specialized hash functions for common types
- Template instantiation for specific types
- Compile-time optimizations

### Error Handling

#### Exception Safety
- **No-throw guarantee**: Basic operations don't throw
- **Strong exception safety**: Operations either complete or leave unchanged
- **Resource cleanup**: RAII ensures proper cleanup

#### Input Validation
- Range checking for indices
- Null pointer validation
- Capacity checking for fixed-size structures

### Thread Safety Considerations

#### Current Implementation
- **Not thread-safe**: Single-threaded design
- **Shared state**: Multiple threads would cause race conditions
- **Lock-free potential**: Some structures could be made lock-free

#### Future Enhancements
- **Mutex protection**: Add locks for thread safety
- **Lock-free algorithms**: Implement lock-free versions
- **Atomic operations**: Use atomic operations where possible

### Testing Strategy

#### Unit Testing
- **Individual operations**: Test each method in isolation
- **Edge cases**: Test boundary conditions
- **Error conditions**: Test exception scenarios

#### Integration Testing
- **Data structure interactions**: Test how structures work together
- **Performance testing**: Measure actual performance characteristics
- **Stress testing**: Test with large datasets

### Optimization Opportunities

#### Compiler Optimizations
- **Inlining**: Mark frequently called functions as inline
- **Loop unrolling**: Unroll small loops for better performance
- **Branch prediction**: Optimize conditional branches

#### Algorithm Optimizations
- **Better hash functions**: Reduce collision probability
- **Memory alignment**: Align data for better cache performance
- **SIMD instructions**: Use vector instructions where applicable

This comprehensive documentation provides the technical foundation for understanding and maintaining the custom data structures in the Social Network Graph System.
