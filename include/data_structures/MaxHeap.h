#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <vector>
#include <stdexcept>

/**
 * @brief Max-heap implementation for finding most popular users
 * @tparam T Data type to store in the heap
 */
template<typename T>
class MaxHeap {
private:
    std::vector<T> heap;
    
    /**
     * @brief Move element up to maintain heap property
     * @param index Index of element to move up
     */
    void heapifyUp(size_t index);
    
    /**
     * @brief Move element down to maintain heap property
     * @param index Index of element to move down
     */
    void heapifyDown(size_t index);
    
    /**
     * @brief Get parent index
     * @param index Child index
     * @return Parent index
     */
    size_t parent(size_t index) const { return (index - 1) / 2; }
    
    /**
     * @brief Get left child index
     * @param index Parent index
     * @return Left child index
     */
    size_t leftChild(size_t index) const { return 2 * index + 1; }
    
    /**
     * @brief Get right child index
     * @param index Parent index
     * @return Right child index
     */
    size_t rightChild(size_t index) const { return 2 * index + 2; }
    
public:
    /**
     * @brief Default constructor
     */
    MaxHeap() = default;
    
    /**
     * @brief Constructor with initial elements
     * @param elements Vector of initial elements
     */
    explicit MaxHeap(const std::vector<T>& elements);
    
    /**
     * @brief Insert a new element
     * @param value The value to insert
     */
    void insert(const T& value);
    
    /**
     * @brief Extract the maximum element
     * @return The maximum element
     * @throws std::runtime_error if heap is empty
     */
    T extractMax();
    
    /**
     * @brief Peek at the maximum element without removing it
     * @return The maximum element
     * @throws std::runtime_error if heap is empty
     */
    T peek() const;
    
    /**
     * @brief Check if heap is empty
     * @return True if empty, false otherwise
     */
    bool isEmpty() const { return heap.empty(); }
    
    /**
     * @brief Get number of elements in heap
     * @return Number of elements
     */
    size_t size() const { return heap.size(); }
    
    /**
     * @brief Clear all elements from heap
     */
    void clear() { heap.clear(); }
    
    /**
     * @brief Get all elements in the heap
     * @return Vector containing all elements
     */
    const std::vector<T>& getElements() const { return heap; }
};

#endif // MAXHEAP_H
