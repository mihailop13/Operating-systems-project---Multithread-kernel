#ifndef PROJECTOS_TRAP_H
#define PROJECTOS_TRAP_H


class Trap {
public:
    static void trapSupervisor();
    enum ecallCause
    {
        MEM_ALLOC = 0x01,
        MEM_FREE = 0x02,
        GET_FREE_MEM = 0x03,
        GET_LARGEST_SEG = 0x04,
		THREAD_CREATE = 0X11,
        THREAD_EXIT = 0x12,
        THREAD_DISPATCH = 0x13,
        SEM_OPEN = 0x21,
        SEM_CLOSE = 0x22,
        SEM_WAIT = 0x23,
        SEM_SIGNAL = 0x24,
        TIME_SLEEP = 0x31,
        GETC = 0x41,
        PUTC = 0x42
    };
private:
    static void trapHandler();
};


#endif //PROJECTOS_TRAP_H