#include "../../include/data_structures/CustomHashTable.h"
#include <algorithm>

template<typename K, typename V>
CustomHashTable<K, V>::CustomHashTable(size_t initialCapacity) 
    : capacity(initialCapacity), size(0) {
    buckets.resize(capacity, nullptr);
}

template<typename K, typename V>
CustomHashTable<K, V>::~CustomHashTable() {
    clear();
}

template<typename K, typename V>
size_t CustomHashTable<K, V>::hashFunction(const K& key) const {
    std::hash<K> hasher;
    return hasher(key) % capacity;
}

template<typename K, typename V>
void CustomHashTable<K, V>::insert(const K& key, const V& value) {
    // Check if rehashing is needed
    if (getLoadFactor() >= LOAD_FACTOR) {
        rehash();
    }
    
    size_t index = hashFunction(key);
    HashNode* current = buckets[index];
    
    // Check if key already exists
    while (current != nullptr) {
        if (current->key == key) {
            current->value = value; // Update existing value
            return;
        }
        current = current->next;
    }
    
    // Insert new node at the beginning of the chain
    HashNode* newNode = new HashNode(key, value);
    newNode->next = buckets[index];
    buckets[index] = newNode;
    size++;
}

template<typename K, typename V>
bool CustomHashTable<K, V>::search(const K& key, V& value) const {
    size_t index = hashFunction(key);
    HashNode* current = buckets[index];
    
    while (current != nullptr) {
        if (current->key == key) {
            value = current->value;
            return true;
        }
        current = current->next;
    }
    
    return false;
}

template<typename K, typename V>
bool CustomHashTable<K, V>::remove(const K& key) {
    size_t index = hashFunction(key);
    HashNode* current = buckets[index];
    HashNode* previous = nullptr;
    
    while (current != nullptr) {
        if (current->key == key) {
            if (previous == nullptr) {
                buckets[index] = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            size--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    
    return false;
}

template<typename K, typename V>
void CustomHashTable<K, V>::rehash() {
    size_t oldCapacity = capacity;
    capacity *= 2;
    std::vector<HashNode*> oldBuckets = std::move(buckets);
    buckets.resize(capacity, nullptr);
    size = 0;
    
    // Rehash all existing elements
    for (size_t i = 0; i < oldCapacity; ++i) {
        HashNode* current = oldBuckets[i];
        while (current != nullptr) {
            HashNode* next = current->next;
            insert(current->key, current->value);
            delete current;
            current = next;
        }
    }
}

template<typename K, typename V>
void CustomHashTable<K, V>::clear() {
    for (size_t i = 0; i < capacity; ++i) {
        HashNode* current = buckets[i];
        while (current != nullptr) {
            HashNode* next = current->next;
            delete current;
            current = next;
        }
        buckets[i] = nullptr;
    }
    size = 0;
}

// Explicit template instantiations
template class CustomHashTable<std::string, std::string>;
template class CustomHashTable<std::string, int>;
template class CustomHashTable<std::string, bool>;
