#include "../h/syscall_cpp.hpp"

void* operator new (size_t size){
    return mem_alloc(size);
}

void operator delete (void* ptr){
    mem_free(ptr);
}

Thread::Thread (void (*body)(void*), void* arg) : body(body), arg(arg){
    myHandle = 0;
}

Thread::Thread(){
    myHandle = 0;
    body = threadWrapper;
    arg = this;
}

void Thread::threadWrapper(void* arg){
    Thread* t = (Thread*)arg;
    t->run();
}

int Thread::start(){
    return thread_create(&myHandle, body, arg);
}

void Thread::dispatch(){
    thread_dispatch();
}

Thread::~Thread(){
}

Semaphore::Semaphore (unsigned init) {
    sem_open(&myHandle, init);
}

int Semaphore::wait(){
    return sem_wait(myHandle);
}

int Semaphore::signal(){
    return sem_signal(myHandle);
}

Semaphore::~Semaphore(){
    if (!myHandle) return;
    sem_close(myHandle);
    myHandle = 0;
}

char Console::getc()
{
    return ::getc();
}

void Console::putc(char c)
{
    ::putc(c);
}