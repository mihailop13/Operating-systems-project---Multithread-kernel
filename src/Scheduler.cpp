#include "../h/Scheduler.h"
#include "../h/Thread.h"

tcbList* Scheduler::readyQueueHead = nullptr;

Scheduler& Scheduler::getInstance(){
    static Scheduler instance;
    return instance;
}

Scheduler::Scheduler(){
    readyQueueHead = nullptr;
}

_thread* Scheduler::peakFirst(){
    if(readyQueueHead) return readyQueueHead->tcb;
    else return nullptr;
}

_thread* Scheduler::get(){
    if(!readyQueueHead) return nullptr;
    tcbList *elem = readyQueueHead;
    _thread* ret = elem->tcb;
    readyQueueHead = readyQueueHead->next;
    delete elem;
    return ret;
}

void Scheduler::put(_thread *thread){
    getInstance();
	tcbList* newTcb = new tcbList(thread,nullptr);
    if(readyQueueHead == nullptr){
        readyQueueHead = newTcb;
    } else{
        tcbList* curr = readyQueueHead;
        while(curr->next){
            curr = curr->next;
        }
        curr->next = newTcb;
    }
}