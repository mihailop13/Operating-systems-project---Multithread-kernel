#ifndef PROJECTOS_SCHEDULER_H
#define PROJECTOS_SCHEDULER_H

#include "syscall_c.h"

class _thread;

struct tcbList{
   _thread *tcb;
   tcbList* next;

   tcbList(_thread *thread, tcbList *next) : tcb(thread), next(next) {}

   void* operator new(size_t size) {
       void* ptr = mem_alloc(size);
       return ptr;
   }

   void operator delete(void* ptr) noexcept {
       mem_free(ptr);
   }
};

class Scheduler {
public:
    static Scheduler& getInstance();
    static _thread* get();
    static _thread* peakFirst();
    static void put(_thread *thread);
private:
    Scheduler();

    //static Scheduler instance;
    static tcbList* readyQueueHead;

    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

    Scheduler(Scheduler&&) = delete;
    Scheduler& operator=(Scheduler&&) = delete;
};


#endif //PROJECTOS_SCHEDULER_H