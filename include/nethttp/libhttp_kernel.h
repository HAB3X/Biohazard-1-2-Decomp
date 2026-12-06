/* The PS2 kernel's threads and semaphores as libhttp uses them. include/kernel.h can't be compiled by ee-gcc. */
#ifndef NETHTTP_LIBHTTP_KERNEL_H
#define NETHTTP_LIBHTTP_KERNEL_H

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option; /* libhttp puts the semaphore's name here */
};

struct ThreadParam {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option; /* libhttp puts the thread's name here */
};

#endif
