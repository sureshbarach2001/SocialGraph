#ifndef CIRCULARQUEUE_H
#define CIRCULARQUEUE_H

#include <stdexcept>

/**
 * @brief Circular queue implementation for efficient notification system
 * @tparam T Data type to store in the queue
 */
template<typename T>
class CircularQueue {
private:
    T* buffer;
    size_t front;
    size_t rear;
    size_t capacity;
    size_t count;
    
public:
    /**
     * @brief Constructor
     * @param cap Initial capacity of the queue
     */
    explicit CircularQueue(size_t cap = 100);
    
    /**
     * @brief Destructor
     */
    ~CircularQueue();
    
    /**
     * @brief Copy constructor
     */
    CircularQueue(const CircularQueue& other);
    
    /**
     * @brief Assignment operator
     */
    CircularQueue& operator=(const CircularQueue& other);
    
    /**
     * @brief Add an item to the rear of the queue
     * @param item The item to enqueue
     * @return True if successful, false if queue is full
     */
    bool enqueue(const T& item);
    
    /**
     * @brief Remove an item from the front of the queue
     * @param item Reference to store the dequeued item
     * @return True if successful, false if queue is empty
     */
    bool dequeue(T& item);
    
    /**
     * @brief Peek at the front item without removing it
     * @param item Reference to store the front item
     * @return True if successful, false if queue is empty
     */
    bool peek(T& item) const;
    
    /**
     * @brief Check if queue is empty
     * @return True if empty, false otherwise
     */
    bool isEmpty() const { return count == 0; }
    
    /**
     * @brief Check if queue is full
     * @return True if full, false otherwise
     */
    bool isFull() const { return count == capacity; }
    
    /**
     * @brief Get current number of items in queue
     * @return Number of items
     */
    size_t size() const { return count; }
    
    /**
     * @brief Get maximum capacity
     * @return Maximum capacity
     */
    size_t getCapacity() const { return capacity; }
    
    /**
     * @brief Clear all items from the queue
     */
    void clear();
};

#endif // CIRCULARQUEUE_H
