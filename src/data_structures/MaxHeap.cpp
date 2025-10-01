#include "../../include/data_structures/MaxHeap.h"

template<typename T>
MaxHeap<T>::MaxHeap(const std::vector<T>& elements) : heap(elements) {
    // Build heap from bottom up
    for (int i = static_cast<int>(heap.size()) / 2 - 1; i >= 0; --i) {
        heapifyDown(static_cast<size_t>(i));
    }
}

template<typename T>
void MaxHeap<T>::insert(const T& value) {
    heap.push_back(value);
    heapifyUp(heap.size() - 1);
}

template<typename T>
T MaxHeap<T>::extractMax() {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    
    T maxValue = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    
    if (!isEmpty()) {
        heapifyDown(0);
    }
    
    return maxValue;
}

template<typename T>
T MaxHeap<T>::peek() const {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    
    return heap[0];
}

template<typename T>
void MaxHeap<T>::heapifyUp(size_t index) {
    if (index == 0) return;
    
    size_t parentIndex = parent(index);
    if (heap[index] > heap[parentIndex]) {
        std::swap(heap[index], heap[parentIndex]);
        heapifyUp(parentIndex);
    }
}

template<typename T>
void MaxHeap<T>::heapifyDown(size_t index) {
    size_t left = leftChild(index);
    size_t right = rightChild(index);
    size_t largest = index;
    
    if (left < heap.size() && heap[left] > heap[largest]) {
        largest = left;
    }
    
    if (right < heap.size() && heap[right] > heap[largest]) {
        largest = right;
    }
    
    if (largest != index) {
        std::swap(heap[index], heap[largest]);
        heapifyDown(largest);
    }
}

// Explicit template instantiations
template class MaxHeap<int>;
template class MaxHeap<std::string>;
