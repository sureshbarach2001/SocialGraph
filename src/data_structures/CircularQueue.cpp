#include "../../include/data_structures/CircularQueue.h"
#include <algorithm>

template<typename T>
CircularQueue<T>::CircularQueue(size_t cap) 
    : capacity(cap), front(0), rear(0), count(0) {
    buffer = new T[capacity];
}

template<typename T>
CircularQueue<T>::~CircularQueue() {
    delete[] buffer;
}

template<typename T>
CircularQueue<T>::CircularQueue(const CircularQueue& other) 
    : capacity(other.capacity), front(other.front), rear(other.rear), count(other.count) {
    buffer = new T[capacity];
    for (size_t i = 0; i < capacity; ++i) {
        buffer[i] = other.buffer[i];
    }
}

template<typename T>
CircularQueue<T>& CircularQueue<T>::operator=(const CircularQueue& other) {
    if (this != &other) {
        delete[] buffer;
        capacity = other.capacity;
        front = other.front;
        rear = other.rear;
        count = other.count;
        buffer = new T[capacity];
        for (size_t i = 0; i < capacity; ++i) {
            buffer[i] = other.buffer[i];
        }
    }
    return *this;
}

template<typename T>
bool CircularQueue<T>::enqueue(const T& item) {
    if (isFull()) {
        return false;
    }
    
    buffer[rear] = item;
    rear = (rear + 1) % capacity;
    count++;
    return true;
}

template<typename T>
bool CircularQueue<T>::dequeue(T& item) {
    if (isEmpty()) {
        return false;
    }
    
    item = buffer[front];
    front = (front + 1) % capacity;
    count--;
    return true;
}

template<typename T>
bool CircularQueue<T>::peek(T& item) const {
    if (isEmpty()) {
        return false;
    }
    
    item = buffer[front];
    return true;
}

template<typename T>
void CircularQueue<T>::clear() {
    front = 0;
    rear = 0;
    count = 0;
}

// Explicit template instantiations for common types
template class CircularQueue<std::string>;
template class CircularQueue<int>;
template class CircularQueue<char>;
