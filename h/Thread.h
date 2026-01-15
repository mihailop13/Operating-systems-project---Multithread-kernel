#ifndef PROJECTOS_THREAD_H
#define PROJECTOS_THREAD_H

#include "Scheduler.h"
#include "../h/syscall_c.h"

class _thread{
public:
	~_thread() {mem_free(stack);}
    using Body = void (*)(void*);
    bool isFinished() const { return finished; }
    void setFinished(bool value) { finished = value; }
    static _thread* thread_create(Body, void*, char*);    //args: body of subroutine, subroutine args, stack
    static _thread* running;
    bool semClosed;

    void* operator new(size_t size) {
        void* ptr = mem_alloc(size);
        return ptr;
    }

    void operator delete(void* ptr) noexcept {
        mem_free(ptr);
    }

	static void dispatch();
	static int thread_exit();
    static void yield(_thread*, _thread*);
private:
    _thread(Body body, void* args, char* stack): semClosed(false),
    context({stack != 0 ? stack : 0,
            (uint64) threadWrapper}), body(body), args(args), finished(false), stack(stack){
        if(body != nullptr){
            Scheduler::put(this);
        }
    }
    struct Context{
        char* sp;        //stack pointer
        size_t ra;       //returning addr
    };
    static void threadWrapper();
    static void contextSwitch(Context *oldContext, Context *runningContext);

    Context context;
    Body body;
    void* args;
    bool finished;
    char* stack;        //start of the stack
};

#endif //PROJECTOS_THREAD_H