#include "../h/Semaphore.h"
#include "../h/Thread.h"

_sem* _sem::sem_open(int val){
    return new _sem(val);
}

_sem::~_sem(){

}

void _sem::unblockAll(){
    while(waitingQueueHead){
        waitingQueueHead->tcb->semClosed = true;
        Scheduler::put(waitingQueueHead->tcb);
        waitingQueueHead = waitingQueueHead->next;
    }

}

int _sem::sem_wait(){
    if(--val < 0){
        threadList* newThread = new threadList(_thread::running, nullptr);
        if(waitingQueueHead == nullptr){
			waitingQueueHead = newThread;
        } else{
            threadList* curr = waitingQueueHead;
            while(curr->next){curr = curr->next;}
            curr->next = newThread;
        }
        _thread *old = _thread::running;
		_thread::running = Scheduler::get();
        _thread::yield(old, _thread::running);
        if(_thread::running->semClosed == true)
            return -1;
    }
	return 0;
}

int _sem::sem_signal(){
	if(val++ < 0 && waitingQueueHead){
		threadList* unblockedThread = waitingQueueHead;
		waitingQueueHead = waitingQueueHead->next;
		Scheduler::put(unblockedThread->tcb);
	}
	return 0;
}