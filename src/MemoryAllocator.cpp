#include "../h/MemoryAllocator.hpp"

//number of free blocks
MemBlockDesc* MemoryAllocator:: headFree = nullptr;
//making instance

void* MemoryAllocator ::mem_alloc(size_t size) {
    getInstance();
    //size is in blocks, covert into bytes
    size = (size + 1)*MEM_BLOCK_SIZE;
    MemBlockDesc *currFree = headFree;
    MemBlockDesc *prev = nullptr;
    while(currFree){
        if(currFree->size >= size){
                if(size + MEM_BLOCK_SIZE < currFree->size) {
                    MemBlockDesc *newDesc = (MemBlockDesc*)((size_t)currFree + MEM_BLOCK_SIZE + size);       //new Desc for remaining mem
                    newDesc->size = currFree->size - size - MEM_BLOCK_SIZE;
                    newDesc->next = currFree ->next;
					if(prev != nullptr)
                    	prev->next = newDesc;
					else
						headFree = newDesc;
                    currFree->size = size;
                } else{
                    if(currFree == headFree){
                        headFree = headFree->next;
                    } else{
                        prev->next = currFree->next;
                    }
                }
            return (void*)((size_t)currFree+MEM_BLOCK_SIZE);
        }
        prev = currFree;
        currFree = currFree->next;
    }
    return nullptr;
}

MemoryAllocator::MemoryAllocator(){
    //start in memory in bytes
    size_t MEM_START = ((size_t)HEAP_START_ADDR + MEM_BLOCK_SIZE - 1)/MEM_BLOCK_SIZE * MEM_BLOCK_SIZE;
    size_t MEM_END = ((size_t)HEAP_END_ADDR)/MEM_BLOCK_SIZE * MEM_BLOCK_SIZE;
    headFree = (MemBlockDesc*) MEM_START;
    headFree->size = MEM_END - MEM_START - MEM_BLOCK_SIZE;
    headFree->next = nullptr;
}

int MemoryAllocator ::mem_free(void* addr) {
    if(addr == nullptr)
        return -1;
    MemBlockDesc* blockToFree = (MemBlockDesc*)((size_t)addr - MEM_BLOCK_SIZE);
    addFreeNode(blockToFree);
    return 0;
}

void MemoryAllocator::addFreeNode(MemBlockDesc* blockToFree){
	if(headFree == nullptr){
		headFree = blockToFree;
	}
	else {
		MemBlockDesc* curr = headFree;
		if(blockToFree < headFree){
			blockToFree -> next = headFree;
			headFree = blockToFree;
		} else{
			MemBlockDesc* prev=curr;
			while(blockToFree > curr){prev = curr;curr = curr->next;}										//sorted in ascending order
			prev->next = blockToFree;
			blockToFree->next = curr;
		}
		curr = headFree;
		while(curr){
			if((char*)curr + MEM_BLOCK_SIZE + curr->size == (char*)curr->next){
				curr->size += curr->next->size + MEM_BLOCK_SIZE;
				curr->next = curr->next->next;
				curr = headFree;
				continue;
			}
			curr = curr->next;
		}
	}
}

MemoryAllocator& MemoryAllocator ::getInstance(){
    static MemoryAllocator instance;
    return instance;
}

size_t MemoryAllocator::getFreeMem(){
    MemBlockDesc* curr= headFree;
    size_t freeSpace = 0;
    while(curr){
        freeSpace += curr->size;
        curr = curr->next;
    }

    return freeSpace;
}

size_t MemoryAllocator::getBiggestSeg(){
    MemBlockDesc* curr= headFree;
    size_t max = 0;
    while(curr){
        if(curr->size > max)
            max = curr->size;
        curr = curr->next;
    }

    return max;
}
