#include "../../include/data_structures/MemoryPool.h"

template<typename T>
MemoryPool<T>::MemoryPool(size_t chunkSize) 
    : freeList(nullptr), blockSize(sizeof(Block)), chunkSize(chunkSize), blocksPerChunk(chunkSize) {
    allocateChunk();
}

template<typename T>
void MemoryPool<T>::allocateChunk() {
    // Allocate memory for the chunk
    auto chunk = std::make_unique<char[]>(blocksPerChunk * blockSize);
    char* chunkPtr = chunk.get();
    
    // Initialize free list
    for (size_t i = 0; i < blocksPerChunk; ++i) {
        Block* block = reinterpret_cast<Block*>(chunkPtr + i * blockSize);
        block->next = freeList;
        freeList = block;
    }
    
    // Store the chunk to keep it alive
    chunks.push_back(std::move(chunk));
}

template<typename T>
T* MemoryPool<T>::allocate() {
    if (freeList == nullptr) {
        allocateChunk();
    }
    
    Block* block = freeList;
    freeList = freeList->next;
    
    return reinterpret_cast<T*>(block->data);
}

template<typename T>
void MemoryPool<T>::deallocate(T* ptr) {
    if (ptr == nullptr) return;
    
    // Add back to free list
    Block* block = reinterpret_cast<Block*>(ptr);
    block->next = freeList;
    freeList = block;
}

// Explicit template instantiations
template class MemoryPool<int>;
template class MemoryPool<std::string>;
