#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include <stdexcept>

/**
 * @brief Doubly linked list implementation for friend requests
 * @tparam T Data type to store in the list
 */
template<typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        
        Node(const T& d) : data(d), next(nullptr), prev(nullptr) {}
    };
    
    Node* head;
    Node* tail;
    size_t size;
    
    /**
     * @brief Find node containing specific data
     * @param data The data to find
     * @return Pointer to node, or nullptr if not found
     */
    Node* findNode(const T& data) const;
    
public:
    /**
     * @brief Default constructor
     */
    DoublyLinkedList();
    
    /**
     * @brief Destructor
     */
    ~DoublyLinkedList();
    
    /**
     * @brief Copy constructor
     */
    DoublyLinkedList(const DoublyLinkedList& other);
    
    /**
     * @brief Assignment operator
     */
    DoublyLinkedList& operator=(const DoublyLinkedList& other);
    
    /**
     * @brief Add element to the front
     * @param data The data to add
     */
    void pushFront(const T& data);
    
    /**
     * @brief Add element to the back
     * @param data The data to add
     */
    void pushBack(const T& data);
    
    /**
     * @brief Remove element from the front
     * @return The removed element
     * @throws std::runtime_error if list is empty
     */
    T popFront();
    
    /**
     * @brief Remove element from the back
     * @return The removed element
     * @throws std::runtime_error if list is empty
     */
    T popBack();
    
    /**
     * @brief Remove specific element
     * @param data The data to remove
     * @return True if element was found and removed, false otherwise
     */
    bool remove(const T& data);
    
    /**
     * @brief Check if element exists in the list
     * @param data The data to search for
     * @return True if found, false otherwise
     */
    bool contains(const T& data) const;
    
    /**
     * @brief Get element at specific index
     * @param index The index
     * @return The element at index
     * @throws std::out_of_range if index is invalid
     */
    T get(size_t index) const;
    
    /**
     * @brief Get first element
     * @return The first element
     * @throws std::runtime_error if list is empty
     */
    T front() const;
    
    /**
     * @brief Get last element
     * @return The last element
     * @throws std::runtime_error if list is empty
     */
    T back() const;
    
    /**
     * @brief Check if list is empty
     * @return True if empty, false otherwise
     */
    bool isEmpty() const { return size == 0; }
    
    /**
     * @brief Get number of elements
     * @return Number of elements
     */
    size_t getSize() const { return size; }
    
    /**
     * @brief Clear all elements
     */
    void clear();
    
    /**
     * @brief Get all elements as vector
     * @return Vector containing all elements
     */
    std::vector<T> toVector() const;
};

#endif // DOUBLYLINKEDLIST_H
