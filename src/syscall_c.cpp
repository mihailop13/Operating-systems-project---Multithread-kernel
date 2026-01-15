#include "../h/syscall_c.h"
#include "../h/Trap.h"
#include "../h/MemoryAllocator.hpp"

template<typename T>
T ecall(int id, ...){
    asm volatile("ecall");
    T ret = 0;
    asm volatile("mv %0, a0" :  "=r"(ret));
    return ret;
}

template<>
void ecall<void>(int id, ...) {
    asm volatile("ecall");
}

void* mem_alloc(size_t size){
    return ecall<void*>(Trap::MEM_ALLOC, (size + MEM_BLOCK_SIZE - 1)/MEM_BLOCK_SIZE);
}

int mem_free(void* addr){
    return ecall<int>(Trap::MEM_FREE, addr);
}

size_t mem_get_free_space(){
    return ecall<size_t>(Trap::GET_FREE_MEM);
}

size_t mem_get_largest_free_block(){
    return ecall<size_t>(Trap::GET_LARGEST_SEG);
}

int thread_create(thread_t* handle, void(*start_routine)(void*),void* arg){
	char* allocatedStack;
	if(start_routine != 0)
        allocatedStack = ((char*)mem_alloc(DEFAULT_STACK_SIZE) + DEFAULT_STACK_SIZE);
    else
        allocatedStack = nullptr;
    return ecall<int>(Trap::THREAD_CREATE, handle, start_routine, arg, allocatedStack);
}

int thread_exit (){
	return ecall<int>(Trap::THREAD_EXIT);
}
void thread_dispatch (){
	ecall<void>(Trap::THREAD_DISPATCH);
}

int sem_open (sem_t* handle,unsigned init){
    return ecall<int>(Trap::SEM_OPEN, handle, init);
}

int sem_close (sem_t handle){
    return ecall<int>(Trap::SEM_CLOSE, handle);
}

int sem_wait (sem_t id){
    return ecall<int>(Trap::SEM_WAIT, id);
}
int sem_signal (sem_t id){
    return ecall<int>(Trap::SEM_SIGNAL, id);
}

char getc (){
    return ecall<char>(Trap::GETC);
}

void putc (char c){
   ecall<void>(Trap::PUTC, c);
}

