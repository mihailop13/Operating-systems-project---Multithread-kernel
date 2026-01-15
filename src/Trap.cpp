#include "../h/Thread.h"
#include "../h/Trap.h"
#include "../h/riscv.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/Semaphore.h"
#include "../lib/console.h"
#include "../h/print.hpp"

void Trap::trapHandler(){
    uint64 volatile sepc = Riscv::r_sepc();
    uint64 r1 =  0;                                       //first argument of call
    asm volatile ("ld %0, 10*8(fp)" :  "=r"(r1));		  //a0
    uint64 scause = Riscv::r_scause();
    volatile uint64 sstatus = Riscv::r_sstatus();
    if (scause == 0x0000000000000008UL || scause == 0x0000000000000009UL)
    {
        // interrupt: no; cause code: environment call from U-mode(8) or S-mode(9)
        switch (r1) {
            case Trap::MEM_ALLOC:{
                uint64 r2 =  0;                        //second argument of call
                asm volatile ("ld %0, 11*8(fp)" :  "=r"(r2));		//a1
                void* allocatedSpace = MemoryAllocator::getInstance().mem_alloc((size_t)r2);
                asm volatile("mv a0, %0" : : "r" (allocatedSpace));
                break;
            }
            case Trap::MEM_FREE:{
                uint64 r2 =  0;                        //second argument of call
                asm volatile ("ld %0, 11*8(fp)" :  "=r"(r2));		//a1
                void* ptr = (void*)r2;
                int status = MemoryAllocator::getInstance().mem_free(ptr);
                asm volatile("mv a0, %0" : : "r" (status));
                break;
            }
            case Trap::GET_FREE_MEM:{
                size_t size = MemoryAllocator::getInstance().getFreeMem();
                asm volatile("mv a0, %0" : : "r" (size));
                break;
            }
            case Trap::GET_LARGEST_SEG:{
                size_t size = MemoryAllocator::getInstance().getBiggestSeg();
                asm volatile("mv a0, %0" : : "r" (size));
                break;
            }
            case Trap::THREAD_CREATE:{
                thread_t* r2 =  0;                       //handle
                asm volatile ("ld %0, 11*8(fp)" :  "=r"(r2));		//a1
                size_t r3 = 0;                           //routine
                asm volatile ("ld %0, 12*8(fp)" :  "=r"(r3));		//a2
                size_t r4 = 0;                           //args
                asm volatile ("ld %0, 13*8(fp)" :  "=r"(r4));		//a3
				size_t allocatedStack = 0;                           //args
                asm volatile ("ld %0, 14*8(fp)" :  "=r"(allocatedStack));		//a3
				*r2 = (thread_t)_thread::thread_create((_thread::Body)r3, (void*)r4, (char*)allocatedStack);
                if(r2 != 0){
                    asm volatile("addi a0, x0, 0");
                } else {
                    asm volatile("addi a0, x0, -1");
                }
                break;
            }
            case Trap::THREAD_EXIT:{
				_thread::thread_exit();
                break;
            }
            case Trap::THREAD_DISPATCH:{
        		_thread::dispatch();
                break;
            }
            case SEM_OPEN:{
                sem_t* r2 =  0;                                     //handle
                asm volatile ("ld %0, 11*8(fp)" :  "=r"(r2));		//a1
                if(r2 == 0){
                    asm volatile("addi a0, x0, -1");
                    break;
                }
                uint64 r3 = 0;                                      //init
                asm volatile ("ld %0, 12*8(fp)" :  "=r"(r3));		//a2
                *r2 = (sem_t)_sem::sem_open(r3);
                if(r2 != 0){
                    asm volatile("addi a0, x0, 0");
                } else {
                    asm volatile("addi a0, x0, -1");
                }
                break;
            }
            case SEM_CLOSE:{
                sem_t r2 =  0;                                     //handle
                asm volatile ("ld %0, 11*8(fp)" :  "=r"(r2));	   //a1
                if(r2 == 0){
                    asm volatile("addi a0, x0, -1");
                    break;
                }
                r2->unblockAll();
				delete r2;
                asm volatile("addi a0, x0, 0");
                thread_dispatch();
                break;
            }
            case SEM_WAIT:{
                sem_t r2 =  0;                                    //handle
                asm volatile ("ld %0, 11*8(fp)" :  "=r"(r2));	   //a1
                if(r2 == 0){
                    asm volatile("addi a0, x0, -1");
                    break;
                }
				int ret = r2->sem_wait();
                asm volatile("mv a0, %0" : : "r" (ret));
                break;
            }
            case SEM_SIGNAL:{
                sem_t r2 =  0;                                    //handle
                asm volatile ("ld %0, 11*8(fp)" :  "=r"(r2));	  //a1
                if(r2 == 0){
                    asm volatile("addi a0, x0, -1");
                    break;
                }
				int ret = r2->sem_signal();
                asm volatile("mv a0, %0" : : "r" (ret));
                break;
            }
            case GETC:{
                char c = __getc();
                asm volatile("mv a0, %0" : : "r" (c));
                break;
            }
            case PUTC:{
                char c;
                asm volatile ("ld %0, 11*8(fp)" :  "=r"(c));
                __putc(c);
                break;
            }
        }
        Riscv::w_sstatus(sstatus);
        Riscv::w_sepc(sepc + 4);
    }else if(scause == 0x8000000000000001UL) {
		Riscv::mc_sip(Riscv::SIP_SSIP);
        Riscv::w_sstatus(sstatus);
        Riscv::w_sepc(sepc);
	}else if(scause == 0x8000000000000009UL){
        // interrupt: yes; cause code: supervisor external interrupt (PLIC; could be keyboard)
        console_handler();
    }
    else{
		uint64 volatile stval= Riscv::r_stval();
		printString1("Error, stval: "); printInteger1(stval);printString1("\n");
        printString1("Error, sepc: "); printInteger1(sepc);printString1("\n");
        printString1("Error, scause: "); printInteger1(scause);printString1("\n");
        asm volatile("li t0, 0x100000");
        asm volatile("li t1, 0x5555");
        asm volatile("sw t1, 0(t0)");
    }
}