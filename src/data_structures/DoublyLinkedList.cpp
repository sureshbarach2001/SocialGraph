#include "../../include/data_structures/DoublyLinkedList.h"
#include <vector>

template<typename T>
DoublyLinkedList<T>::DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

template<typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {
    clear();
}

template<typename T>
DoublyLinkedList<T>::DoublyLinkedList(const DoublyLinkedList& other) 
    : head(nullptr), tail(nullptr), size(0) {
    Node* current = other.head;
    while (current != nullptr) {
        pushBack(current->data);
        current = current->next;
    }
}

template<typename T>
DoublyLinkedList<T>& DoublyLinkedList<T>::operator=(const DoublyLinkedList& other) {
    if (this != &other) {
        clear();
        Node* current = other.head;
        while (current != nullptr) {
            pushBack(current->data);
            current = current->next;
        }
    }
    return *this;
}

template<typename T>
void DoublyLinkedList<T>::pushFront(const T& data) {
    Node* newNode = new Node(data);
    
    if (isEmpty()) {
        head = tail = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    size++;
}

template<typename T>
void DoublyLinkedList<T>::pushBack(const T& data) {
    Node* newNode = new Node(data);
    
    if (isEmpty()) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
}

template<typename T>
T DoublyLinkedList<T>::popFront() {
    if (isEmpty()) {
        throw std::runtime_error("List is empty");
    }
    
    T data = head->data;
    Node* temp = head;
    
    if (head == tail) {
        head = tail = nullptr;
    } else {
        head = head->next;
        head->prev = nullptr;
    }
    
    delete temp;
    size--;
    return data;
}

template<typename T>
T DoublyLinkedList<T>::popBack() {
    if (isEmpty()) {
        throw std::runtime_error("List is empty");
    }
    
    T data = tail->data;
    Node* temp = tail;
    
    if (head == tail) {
        head = tail = nullptr;
    } else {
        tail = tail->prev;
        tail->next = nullptr;
    }
    
    delete temp;
    size--;
    return data;
}

template<typename T>
bool DoublyLinkedList<T>::remove(const T& data) {
    Node* nodeToRemove = findNode(data);
    if (nodeToRemove == nullptr) {
        return false;
    }
    
    if (nodeToRemove == head) {
        popFront();
    } else if (nodeToRemove == tail) {
        popBack();
    } else {
        nodeToRemove->prev->next = nodeToRemove->next;
        nodeToRemove->next->prev = nodeToRemove->prev;
        delete nodeToRemove;
        size--;
    }
    
    return true;
}

template<typename T>
bool DoublyLinkedList<T>::contains(const T& data) const {
    return findNode(data) != nullptr;
}

template<typename T>
T DoublyLinkedList<T>::get(size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Index out of range");
    }
    
    Node* current = head;
    for (size_t i = 0; i < index; ++i) {
        current = current->next;
    }
    
    return current->data;
}

template<typename T>
T DoublyLinkedList<T>::front() const {
    if (isEmpty()) {
        throw std::runtime_error("List is empty");
    }
    return head->data;
}

template<typename T>
T DoublyLinkedList<T>::back() const {
    if (isEmpty()) {
        throw std::runtime_error("List is empty");
    }
    return tail->data;
}

template<typename T>
void DoublyLinkedList<T>::clear() {
    while (!isEmpty()) {
        popFront();
    }
}

template<typename T>
std::vector<T> DoublyLinkedList<T>::toVector() const {
    std::vector<T> result;
    Node* current = head;
    while (current != nullptr) {
        result.push_back(current->data);
        current = current->next;
    }
    return result;
}

template<typename T>
typename DoublyLinkedList<T>::Node* DoublyLinkedList<T>::findNode(const T& data) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data == data) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// Explicit template instantiations
template class DoublyLinkedList<std::string>;
template class DoublyLinkedList<int>;
