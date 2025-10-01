# 📚 API Reference Documentation

## Overview

This document provides comprehensive API reference for all classes, methods, and functions in the Social Network Graph System. Each component is documented with detailed descriptions, parameters, return values, and usage examples.

## 📋 Table of Contents

1. [Data Structures](#data-structures)
2. [Node Classes](#node-classes)
3. [Main System Classes](#main-system-classes)
4. [Utility Classes](#utility-classes)
5. [Error Handling](#error-handling)
6. [Usage Examples](#usage-examples)

---

## Data Structures

### CustomHashTable<K, V>

A custom hash table implementation with chaining collision resolution.

#### Template Parameters
- `K`: Key type
- `V`: Value type

#### Public Methods

##### Constructor
```cpp
explicit CustomHashTable(size_t initialCapacity = 16)
```
**Description**: Creates a new hash table with specified initial capacity.

**Parameters**:
- `initialCapacity`: Initial number of buckets (default: 16)

**Time Complexity**: O(1)

**Example**:
```cpp
CustomHashTable<std::string, int> userTable(100);
```

##### Destructor
```cpp
~CustomHashTable()
```
**Description**: Cleans up all allocated memory.

**Time Complexity**: O(n)

##### insert
```cpp
void insert(const K& key, const V& value)
```
**Description**: Inserts a key-value pair into the hash table.

**Parameters**:
- `key`: The key to insert
- `value`: The value to associate with the key

**Time Complexity**: O(1) average, O(n) worst case

**Example**:
```cpp
userTable.insert("alice", 25);
```

##### search
```cpp
bool search(const K& key, V& value) const
```
**Description**: Searches for a value by key.

**Parameters**:
- `key`: The key to search for
- `value`: Reference to store the found value

**Returns**: `true` if key found, `false` otherwise

**Time Complexity**: O(1) average, O(n) worst case

**Example**:
```cpp
int age;
if (userTable.search("alice", age)) {
    std::cout << "Alice's age: " << age << std::endl;
}
```

##### remove
```cpp
bool remove(const K& key)
```
**Description**: Removes a key-value pair from the hash table.

**Parameters**:
- `key`: The key to remove

**Returns**: `true` if key was found and removed, `false` otherwise

**Time Complexity**: O(1) average, O(n) worst case

**Example**:
```cpp
if (userTable.remove("alice")) {
    std::cout << "Alice removed successfully" << std::endl;
}
```

##### isEmpty
```cpp
bool isEmpty() const
```
**Description**: Checks if the hash table is empty.

**Returns**: `true` if empty, `false` otherwise

**Time Complexity**: O(1)

##### getSize
```cpp
size_t getSize() const
```
**Description**: Returns the number of elements in the hash table.

**Returns**: Number of elements

**Time Complexity**: O(1)

---

### CircularQueue<T>

A circular queue implementation for efficient notification delivery.

#### Template Parameters
- `T`: Data type to store in the queue

#### Public Methods

##### Constructor
```cpp
explicit CircularQueue(size_t cap = 100)
```
**Description**: Creates a new circular queue with specified capacity.

**Parameters**:
- `cap`: Maximum number of elements (default: 100)

**Time Complexity**: O(1)

**Example**:
```cpp
CircularQueue<std::string> notificationQueue(1000);
```

##### Destructor
```cpp
~CircularQueue()
```
**Description**: Cleans up allocated memory.

**Time Complexity**: O(1)

##### enqueue
```cpp
bool enqueue(const T& item)
```
**Description**: Adds an item to the rear of the queue.

**Parameters**:
- `item`: The item to enqueue

**Returns**: `true` if successful, `false` if queue is full

**Time Complexity**: O(1)

**Example**:
```cpp
if (notificationQueue.enqueue("New friend request")) {
    std::cout << "Notification queued" << std::endl;
}
```

##### dequeue
```cpp
bool dequeue(T& item)
```
**Description**: Removes an item from the front of the queue.

**Parameters**:
- `item`: Reference to store the dequeued item

**Returns**: `true` if successful, `false` if queue is empty

**Time Complexity**: O(1)

**Example**:
```cpp
std::string notification;
if (notificationQueue.dequeue(notification)) {
    std::cout << "Processing: " << notification << std::endl;
}
```

##### peek
```cpp
bool peek(T& item) const
```
**Description**: Views the front item without removing it.

**Parameters**:
- `item`: Reference to store the front item

**Returns**: `true` if successful, `false` if queue is empty

**Time Complexity**: O(1)

##### isEmpty
```cpp
bool isEmpty() const
```
**Description**: Checks if the queue is empty.

**Returns**: `true` if empty, `false` otherwise

**Time Complexity**: O(1)

##### isFull
```cpp
bool isFull() const
```
**Description**: Checks if the queue is full.

**Returns**: `true` if full, `false` otherwise

**Time Complexity**: O(1)

---

### MinHeap<T>

A min-heap implementation for finding least active users.

#### Template Parameters
- `T`: Data type to store in the heap

#### Public Methods

##### Constructor
```cpp
MinHeap()
explicit MinHeap(const std::vector<T>& elements)
```
**Description**: Creates a new min-heap, optionally with initial elements.

**Parameters**:
- `elements`: Initial elements to heapify (optional)

**Time Complexity**: O(1) or O(n) for constructor with elements

**Example**:
```cpp
MinHeap<int> activityHeap;
MinHeap<UserNode> userHeap(initialUsers);
```

##### insert
```cpp
void insert(const T& value)
```
**Description**: Inserts a new element into the heap.

**Parameters**:
- `value`: The value to insert

**Time Complexity**: O(log n)

**Example**:
```cpp
activityHeap.insert(42);
```

##### extractMin
```cpp
T extractMin()
```
**Description**: Removes and returns the minimum element.

**Returns**: The minimum element

**Throws**: `std::runtime_error` if heap is empty

**Time Complexity**: O(log n)

**Example**:
```cpp
try {
    int minValue = activityHeap.extractMin();
    std::cout << "Minimum value: " << minValue << std::endl;
} catch (const std::runtime_error& e) {
    std::cout << "Heap is empty" << std::endl;
}
```

##### peek
```cpp
T peek() const
```
**Description**: Views the minimum element without removing it.

**Returns**: The minimum element

**Throws**: `std::runtime_error` if heap is empty

**Time Complexity**: O(1)

##### isEmpty
```cpp
bool isEmpty() const
```
**Description**: Checks if the heap is empty.

**Returns**: `true` if empty, `false` otherwise

**Time Complexity**: O(1)

---

### MaxHeap<T>

A max-heap implementation for finding most popular users.

#### Template Parameters
- `T`: Data type to store in the heap

#### Public Methods

Similar to MinHeap but with maximum element operations:

##### extractMax
```cpp
T extractMax()
```
**Description**: Removes and returns the maximum element.

**Returns**: The maximum element

**Throws**: `std::runtime_error` if heap is empty

**Time Complexity**: O(log n)

---

### DoublyLinkedList<T>

A doubly linked list implementation for friend requests.

#### Template Parameters
- `T`: Data type to store in the list

#### Public Methods

##### Constructor
```cpp
DoublyLinkedList()
```
**Description**: Creates an empty doubly linked list.

**Time Complexity**: O(1)

##### pushFront
```cpp
void pushFront(const T& data)
```
**Description**: Adds an element to the front of the list.

**Parameters**:
- `data`: The data to add

**Time Complexity**: O(1)

**Example**:
```cpp
DoublyLinkedList<std::string> requests;
requests.pushFront("alice");
```

##### pushBack
```cpp
void pushBack(const T& data)
```
**Description**: Adds an element to the back of the list.

**Parameters**:
- `data`: The data to add

**Time Complexity**: O(1)

##### remove
```cpp
bool remove(const T& data)
```
**Description**: Removes the first occurrence of the specified data.

**Parameters**:
- `data`: The data to remove

**Returns**: `true` if found and removed, `false` otherwise

**Time Complexity**: O(n)

##### contains
```cpp
bool contains(const T& data) const
```
**Description**: Checks if the list contains the specified data.

**Parameters**:
- `data`: The data to search for

**Returns**: `true` if found, `false` otherwise

**Time Complexity**: O(n)

---

## Node Classes

### UserNode

Represents a user in the social network.

#### Public Methods

##### Constructor
```cpp
UserNode()
UserNode(const std::string& id, const std::string& userName, 
         int userAge, const std::string& userLocation, const std::string& userBio)
```
**Description**: Creates a new user node.

**Parameters**:
- `id`: Unique user identifier
- `userName`: User's display name
- `userAge`: User's age
- `userLocation`: User's location
- `userBio`: User's biography

**Example**:
```cpp
UserNode user("alice", "Alice Johnson", 25, "New York", "Software engineer");
```

##### Getters
```cpp
const std::string& getUserId() const
const std::string& getName() const
int getAge() const
const std::string& getLocation() const
const std::string& getBio() const
bool getIsActive() const
int getFriendCount() const
int getActivityScore() const
```
**Description**: Accessor methods for user properties.

**Returns**: Respective property values

##### Setters
```cpp
void setName(const std::string& newName)
void setAge(int newAge)
void setLocation(const std::string& newLocation)
void setBio(const std::string& newBio)
void setIsActive(bool active)
void setFriendCount(int count)
void setActivityScore(int score)
```
**Description**: Mutator methods for user properties.

**Parameters**:
- Respective property values

##### updateActivity
```cpp
void updateActivity()
```
**Description**: Updates the last activity time and increments activity score.

**Time Complexity**: O(1)

##### addFriend
```cpp
void addFriend()
```
**Description**: Increments friend count and updates activity.

**Time Complexity**: O(1)

##### removeFriend
```cpp
void removeFriend()
```
**Description**: Decrements friend count and updates activity.

**Time Complexity**: O(1)

---

### FriendNode

Represents a friendship connection between two users.

#### Public Methods

##### Constructor
```cpp
FriendNode()
FriendNode(const std::string& user1, const std::string& user2)
```
**Description**: Creates a new friendship node.

**Parameters**:
- `user1`: First user's ID
- `user2`: Second user's ID

##### involvesUser
```cpp
bool involvesUser(const std::string& userId) const
```
**Description**: Checks if this friendship involves the specified user.

**Parameters**:
- `userId`: User ID to check

**Returns**: `true` if involved, `false` otherwise

**Time Complexity**: O(1)

##### getFriendOf
```cpp
std::string getFriendOf(const std::string& userId) const
```
**Description**: Gets the friend of the specified user in this friendship.

**Parameters**:
- `userId`: User ID to get friend of

**Returns**: Friend's user ID, or empty string if not found

**Time Complexity**: O(1)

---

### NotificationNode

Represents a notification in the system.

#### Public Methods

##### Constructor
```cpp
NotificationNode()
NotificationNode(const std::string& id, const std::string& targetUserId, 
                 const std::string& msg, NotificationType notificationType, 
                 int priorityLevel = 2)
```
**Description**: Creates a new notification node.

**Parameters**:
- `id`: Unique notification identifier
- `targetUserId`: Target user's ID
- `msg`: Notification message
- `notificationType`: Type of notification
- `priorityLevel`: Priority level (1=high, 2=medium, 3=low)

##### markAsRead
```cpp
void markAsRead()
```
**Description**: Marks the notification as read.

**Time Complexity**: O(1)

---

## Main System Classes

### SocialGraph

The main class orchestrating all social network operations.

#### Public Methods

##### User Management

##### addUser
```cpp
bool addUser(const std::string& userId, const std::string& name, 
             int age, const std::string& location, const std::string& bio)
```
**Description**: Adds a new user to the social network.

**Parameters**:
- `userId`: Unique user identifier
- `name`: User's display name
- `age`: User's age
- `location`: User's location
- `bio`: User's biography

**Returns**: `true` if successful, `false` if user already exists

**Time Complexity**: O(1) average

##### removeUser
```cpp
bool removeUser(const std::string& userId)
```
**Description**: Removes a user from the social network.

**Parameters**:
- `userId`: User ID to remove

**Returns**: `true` if successful, `false` if user not found

**Time Complexity**: O(n) where n is number of friends

##### Friend Management

##### addFriend
```cpp
bool addFriend(const std::string& userId1, const std::string& userId2)
```
**Description**: Creates a friendship between two users.

**Parameters**:
- `userId1`: First user's ID
- `userId2`: Second user's ID

**Returns**: `true` if successful, `false` if users don't exist or already friends

**Time Complexity**: O(1)

##### areFriends
```cpp
bool areFriends(const std::string& userId1, const std::string& userId2) const
```
**Description**: Checks if two users are friends.

**Parameters**:
- `userId1`: First user's ID
- `userId2`: Second user's ID

**Returns**: `true` if friends, `false` otherwise

**Time Complexity**: O(1) average

##### Graph Algorithms

##### findShortestPath
```cpp
std::vector<std::string> findShortestPath(const std::string& fromUserId, 
                                         const std::string& toUserId) const
```
**Description**: Finds the shortest path between two users using BFS.

**Parameters**:
- `fromUserId`: Source user ID
- `toUserId`: Destination user ID

**Returns**: Vector of user IDs representing the path, empty if no path exists

**Time Complexity**: O(V + E) where V is vertices, E is edges

##### areConnected
```cpp
bool areConnected(const std::string& userId1, const std::string& userId2) const
```
**Description**: Checks if two users are connected in the network.

**Parameters**:
- `userId1`: First user's ID
- `userId2`: Second user's ID

**Returns**: `true` if connected, `false` otherwise

**Time Complexity**: O(V + E)

##### Analytics

##### getMostPopularUsers
```cpp
std::vector<UserNode> getMostPopularUsers(int count = 10) const
```
**Description**: Returns the most popular users by friend count.

**Parameters**:
- `count`: Number of users to return (default: 10)

**Returns**: Vector of UserNode objects sorted by popularity

**Time Complexity**: O(count * log n)

##### getLeastActiveUsers
```cpp
std::vector<UserNode> getLeastActiveUsers(int count = 10) const
```
**Description**: Returns the least active users by activity score.

**Parameters**:
- `count`: Number of users to return (default: 10)

**Returns**: Vector of UserNode objects sorted by activity

**Time Complexity**: O(count * log n)

---

## Utility Classes

### SocialGraphUtils

Static utility class for UI and helper functions.

#### Static Methods

##### displayMainMenu
```cpp
static void displayMainMenu()
```
**Description**: Displays the main menu interface.

##### getUserInput
```cpp
static std::string getUserInput(const std::string& prompt)
```
**Description**: Gets user input with validation.

**Parameters**:
- `prompt`: Prompt to display to user

**Returns**: User input string

##### getIntInput
```cpp
static int getIntInput(const std::string& prompt, int min = INT_MIN, int max = INT_MAX)
```
**Description**: Gets integer input with range validation.

**Parameters**:
- `prompt`: Prompt to display
- `min`: Minimum allowed value
- `max`: Maximum allowed value

**Returns**: Validated integer input

##### Validation Methods
```cpp
static bool isValidUserId(const std::string& userId)
static bool isValidName(const std::string& name)
static bool isValidAge(int age)
```
**Description**: Input validation methods.

**Parameters**:
- Respective input values

**Returns**: `true` if valid, `false` otherwise

---

## Error Handling

### Exception Types

#### std::runtime_error
Thrown when:
- Heap operations on empty heap
- Invalid operations on empty data structures

#### std::out_of_range
Thrown when:
- Accessing invalid indices in lists
- Index out of bounds

#### std::invalid_argument
Thrown when:
- Invalid input parameters
- Validation failures

### Error Handling Best Practices

1. **Input Validation**: All user inputs are validated before processing
2. **Graceful Degradation**: System continues operation after non-critical errors
3. **User Feedback**: Clear error messages displayed to users
4. **Logging**: Errors are logged for debugging purposes
5. **Resource Cleanup**: Proper cleanup in exception scenarios

---

## Usage Examples

### Basic User Management
```cpp
SocialGraph socialGraph;

// Add users
socialGraph.addUser("alice", "Alice Johnson", 25, "New York", "Software engineer");
socialGraph.addUser("bob", "Bob Smith", 30, "California", "Photographer");

// Add friendship
socialGraph.addFriend("alice", "bob");

// Check if friends
if (socialGraph.areFriends("alice", "bob")) {
    std::cout << "Alice and Bob are friends!" << std::endl;
}
```

### Graph Algorithms
```cpp
// Find shortest path
std::vector<std::string> path = socialGraph.findShortestPath("alice", "bob");
if (!path.empty()) {
    std::cout << "Path found: ";
    for (const auto& userId : path) {
        std::cout << userId << " -> ";
    }
    std::cout << std::endl;
}
```

### Analytics
```cpp
// Get most popular users
std::vector<UserNode> popular = socialGraph.getMostPopularUsers(5);
for (const auto& user : popular) {
    std::cout << user.getName() << " has " << user.getFriendCount() << " friends" << std::endl;
}
```

### Data Structure Usage
```cpp
// Custom hash table
CustomHashTable<std::string, int> userAges;
userAges.insert("alice", 25);
userAges.insert("bob", 30);

int age;
if (userAges.search("alice", age)) {
    std::cout << "Alice is " << age << " years old" << std::endl;
}

// Circular queue
CircularQueue<std::string> notifications(100);
notifications.enqueue("New friend request");
notifications.enqueue("Profile updated");

std::string notification;
while (notifications.dequeue(notification)) {
    std::cout << "Processing: " << notification << std::endl;
}

// Min heap
MinHeap<int> activityScores;
activityScores.insert(10);
activityScores.insert(5);
activityScores.insert(15);

int minScore = activityScores.extractMin(); // Returns 5
```

This API reference provides comprehensive documentation for all components of the Social Network Graph System, enabling developers to understand and effectively use the system's capabilities.
