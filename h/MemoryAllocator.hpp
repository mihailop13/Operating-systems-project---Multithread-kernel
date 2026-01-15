#ifndef PROJECTOS_MEMORYALLOCATOR_H
#define PROJECTOS_MEMORYALLOCATOR_H

#include "../lib/hw.h"

struct MemBlockDesc{        //header for one block in memory
    size_t size;            //size in bytes
    MemBlockDesc *next;
};

class MemoryAllocator {     //singleton class

public:
    static void* mem_alloc(size_t size);
    static int mem_free(void*);
    static MemoryAllocator& getInstance();
    static size_t getFreeMem();
    static size_t getBiggestSeg();
private:
    MemoryAllocator();
    ~MemoryAllocator() = default;
    static MemBlockDesc *headFree;
    static void addFreeNode(MemBlockDesc*);

    MemoryAllocator(const MemoryAllocator&) = delete;
    MemoryAllocator& operator=(const MemoryAllocator&) = delete;

    MemoryAllocator(MemoryAllocator&&) = delete;
    MemoryAllocator& operator=(MemoryAllocator&&) = delete;
};


#endif //PROJECTOS_MEMORYALLOCATOR_H
