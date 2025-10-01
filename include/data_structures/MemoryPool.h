#ifndef MEMORYPOOL_H
#define MEMORYPOOL_H

#include <vector>
#include <memory>
#include <cstddef>

/**
 * @brief Memory pool allocator for efficient node allocation
 * @tparam T Type of objects to allocate
 */
template<typename T>
class MemoryPool {
private:
    struct Block {
        alignas(T) char data[sizeof(T)];
        Block* next;
    };
    
    Block* freeList;
    std::vector<std::unique_ptr<char[]>> chunks;
    size_t blockSize;
    size_t chunkSize;
    size_t blocksPerChunk;
    
    /**
     * @brief Allocate a new chunk of memory
     */
    void allocateChunk();
    
public:
    /**
     * @brief Constructor
     * @param chunkSize Number of blocks per chunk
     */
    explicit MemoryPool(size_t chunkSize = 1024);
    
    /**
     * @brief Destructor
     */
    ~MemoryPool() = default;
    
    /**
     * @brief Allocate a new object
     * @return Pointer to allocated object, or nullptr if allocation fails
     */
    T* allocate();
    
    /**
     * @brief Deallocate an object
     * @param ptr Pointer to object to deallocate
     */
    void deallocate(T* ptr);
    
    /**
     * @brief Get number of allocated chunks
     * @return Number of chunks
     */
    size_t getChunkCount() const { return chunks.size(); }
    
    /**
     * @brief Get total capacity
     * @return Total number of blocks that can be allocated
     */
    size_t getCapacity() const { return chunks.size() * blocksPerChunk; }
};

#endif // MEMORYPOOL_H
