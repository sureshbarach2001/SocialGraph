#include "../../include/data_structures/MinHeap.h"

template<typename T>
MinHeap<T>::MinHeap(const std::vector<T>& elements) : heap(elements) {
    // Build heap from bottom up
    for (int i = static_cast<int>(heap.size()) / 2 - 1; i >= 0; --i) {
        heapifyDown(static_cast<size_t>(i));
    }
}

template<typename T>
void MinHeap<T>::insert(const T& value) {
    heap.push_back(value);
    heapifyUp(heap.size() - 1);
}

template<typename T>
T MinHeap<T>::extractMin() {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    
    T minValue = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    
    if (!isEmpty()) {
        heapifyDown(0);
    }
    
    return minValue;
}

template<typename T>
T MinHeap<T>::peek() const {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    
    return heap[0];
}

template<typename T>
void MinHeap<T>::heapifyUp(size_t index) {
    if (index == 0) return;
    
    size_t parentIndex = parent(index);
    if (heap[index] < heap[parentIndex]) {
        std::swap(heap[index], heap[parentIndex]);
        heapifyUp(parentIndex);
    }
}

template<typename T>
void MinHeap<T>::heapifyDown(size_t index) {
    size_t left = leftChild(index);
    size_t right = rightChild(index);
    size_t smallest = index;
    
    if (left < heap.size() && heap[left] < heap[smallest]) {
        smallest = left;
    }
    
    if (right < heap.size() && heap[right] < heap[smallest]) {
        smallest = right;
    }
    
    if (smallest != index) {
        std::swap(heap[index], heap[smallest]);
        heapifyDown(smallest);
    }
}

// Explicit template instantiations
template class MinHeap<int>;
template class MinHeap<std::string>;
