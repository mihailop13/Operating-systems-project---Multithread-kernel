#include "../h/syscall_cpp.hpp"
#include "../h/Scheduler.h"
#include "../h/Trap.h"
#include "../h/Thread.h"
#include "../h/riscv.hpp"
#include "../h/print.hpp"

extern void userMain();

bool userThreadDone = false;
bool idleDone = false;
thread_t main_thread;

void idle(void* arg)
{
    while (!userThreadDone && Scheduler::peakFirst() != main_thread)
    {
        thread_dispatch();
    }
    idleDone = true;
}
int main()
{
    Riscv::w_stvec((uint64) &Trap::trapSupervisor);

    thread_create(&main_thread,nullptr,nullptr);
    _thread::running = main_thread;

    Thread* idleThread = new Thread(idle, nullptr);
    idleThread->start();
    Thread* userThread = new Thread((void(*)(void*))userMain, nullptr);
	userThread->start();
    thread_dispatch();
    while(!idleDone) {
        thread_dispatch();
    }
	userThreadDone = true;
    delete userThread;
    delete idleThread;
    return 0;
}