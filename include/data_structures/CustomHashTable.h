#ifndef CUSTOMHASHTABLE_H
#define CUSTOMHASHTABLE_H

#include <vector>
#include <string>
#include <functional>

/**
 * @brief Custom hash table implementation with chaining collision resolution
 * @tparam K Key type
 * @tparam V Value type
 */
template<typename K, typename V>
class CustomHashTable {
private:
    struct HashNode {
        K key;
        V value;
        HashNode* next;
        
        HashNode(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };
    
    std::vector<HashNode*> buckets;
    size_t size;
    size_t capacity;
    static constexpr double LOAD_FACTOR = 0.75;
    
    size_t hashFunction(const K& key) const;
    void rehash();
    void clear();
    
public:
    /**
     * @brief Constructor
     * @param initialCapacity Initial capacity of the hash table
     */
    explicit CustomHashTable(size_t initialCapacity = 16);
    
    /**
     * @brief Destructor
     */
    ~CustomHashTable();
    
    /**
     * @brief Insert a key-value pair
     * @param key The key
     * @param value The value
     */
    void insert(const K& key, const V& value);
    
    /**
     * @brief Search for a value by key
     * @param key The key to search for
     * @param value Reference to store the found value
     * @return True if key found, false otherwise
     */
    bool search(const K& key, V& value) const;
    
    /**
     * @brief Remove a key-value pair
     * @param key The key to remove
     * @return True if key was found and removed, false otherwise
     */
    bool remove(const K& key);
    
    /**
     * @brief Check if hash table is empty
     * @return True if empty, false otherwise
     */
    bool isEmpty() const { return size == 0; }
    
    /**
     * @brief Get current size
     * @return Number of elements in the hash table
     */
    size_t getSize() const { return size; }
    
    /**
     * @brief Get current capacity
     * @return Current capacity of the hash table
     */
    size_t getCapacity() const { return capacity; }
    
    /**
     * @brief Get load factor
     * @return Current load factor
     */
    double getLoadFactor() const { return static_cast<double>(size) / capacity; }
};

// Specialization for string keys
template<>
size_t CustomHashTable<std::string, std::string>::hashFunction(const std::string& key) const {
    std::hash<std::string> hasher;
    return hasher(key) % capacity;
}

template<>
size_t CustomHashTable<std::string, int>::hashFunction(const std::string& key) const {
    std::hash<std::string> hasher;
    return hasher(key) % capacity;
}

template<>
size_t CustomHashTable<std::string, bool>::hashFunction(const std::string& key) const {
    std::hash<std::string> hasher;
    return hasher(key) % capacity;
}

#endif // CUSTOMHASHTABLE_H
