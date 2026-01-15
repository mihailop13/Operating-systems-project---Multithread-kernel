#ifndef PROJECTOS_SEMAPHORE_H
#define PROJECTOS_SEMAPHORE_H

#include "syscall_c.h"

struct threadList{
   _thread *tcb;
   threadList* next;

   threadList(_thread *thread, threadList *next) : tcb(thread), next(next) {}

   void* operator new(size_t size) {
       void* ptr = mem_alloc(size);
       return ptr;
   }

   void operator delete(void* ptr) noexcept {
       mem_free(ptr);
   }
};

class _sem {
public:
static _sem* sem_open(int init);

~_sem();

int sem_wait();
int sem_signal();
void unblockAll();

void* operator new(size_t size) {
    void* ptr = mem_alloc(size);
    return ptr;
}

void operator delete(void* ptr) noexcept {
    mem_free(ptr);
}
private:
    _sem(int init) {val = init; waitingQueueHead = nullptr;}
    int val;
    threadList* waitingQueueHead;
};


#endif //PROJECTOS_SEMAPHORE_H