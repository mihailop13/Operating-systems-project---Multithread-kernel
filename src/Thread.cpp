#include "../h/Thread.h"
#include "../h/riscv.hpp"

_thread* _thread::running = nullptr;

_thread* _thread :: thread_create(Body body, void* args, char* stack){
    return new _thread(body, args, stack);
}

void _thread::yield(_thread* old, _thread* newThread){
    Riscv::pushRegisters();
    _thread::contextSwitch(&old->context, &newThread->context);
    Riscv::popRegisters();
}

void _thread::dispatch()
{
    _thread *old = _thread::running;
    if (old->isFinished() == false) {
        Scheduler::put(old);
    }
    running = Scheduler::get();
    _thread::contextSwitch(&old->context, &running->context);
}

void _thread::threadWrapper()
{
    Riscv::popSppSpie();
    running->body(running->args);
    running->setFinished(true);
    thread_dispatch();
}

int _thread::thread_exit(){
	running->setFinished(true);
	thread_dispatch();
	return -1;
}