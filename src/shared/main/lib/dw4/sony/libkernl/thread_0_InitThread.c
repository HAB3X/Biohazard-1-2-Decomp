// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define _StartThread StartThread

#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"

typedef unsigned int u_int;

#define STATUS_EIE 0x10000

#define TOP_THREAD_STACK_SIZE 1024
#define TOP_THREAD_REQUESTS 512

#define DELAY_ERROR_INTERRUPTS_DISABLED 0x80008008
#define DELAY_ERROR_NO_SEMAPHORE 0x80008003

extern enum ThreadRequestCommand {
    THREAD_REQUEST_WAKEUP,
    THREAD_REQUEST_ROTATE_READY_QUEUE,
    THREAD_REQUEST_SUSPEND
};

typedef struct {
    unsigned char command;
    unsigned char arg;
} ThreadRequest;

typedef struct {
    int readIndex;
    int writeIndex;
    ThreadRequest entries[TOP_THREAD_REQUESTS];
} ThreadRequestQueue;

int _iWakeupThread(int thread);
int _iSuspendThread(int thread);
int RotateThreadReadyQueue(int priority);

extern int topId;
extern char stack[TOP_THREAD_STACK_SIZE];
extern int topSema;
extern ThreadRequestQueue topArg;

static inline int iGetThreadId(void) {
    int thread;
    __asm__("li $3,-47\n\tsyscall\n\tmove %0,$2" : "=r"(thread) : : "$2", "$3", "memory");
    return thread;
}

void topThread(ThreadRequestQueue *queue);


// src: DW4 src/sony/libkernl/thread.c InitThread
int InitThread(void) {
    struct ThreadParam thread;
    struct SemaParam sema;
    if (topId > 0) return -1;
    sema.initCount = 0;
    sema.maxCount = 255;
    topSema = CreateSema(&sema);
    if (topSema < 0) return -1;
    thread.entry = (void (*)(void *))topThread;
    thread.stack = stack;
    thread.stackSize = TOP_THREAD_STACK_SIZE;
    thread.gpReg = _gp;
    thread.initPriority = 0;
    topId = CreateThread(&thread);
    if (topId < 0) {
        DeleteSema(topSema);
        return -1;
    }
    topArg.readIndex = 0;
    topArg.writeIndex = 0;
    _StartThread(topId, &topArg);
    ChangeThreadPriority(GetThreadId(), 1);
    return topId;
}

int iWakeupThread(int thread);

int iRotateThreadReadyQueue(int priority);

int iSuspendThread(int thread);

int _DelayThreadHandler(int id, int scheduled, int actual, void *sema);

int DelayThread(u_int usec);

int _DelayThreadHandler(int id, int scheduled, int actual, void *sema);
