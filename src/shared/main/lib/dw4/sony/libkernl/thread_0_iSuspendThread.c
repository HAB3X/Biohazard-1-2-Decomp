// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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
int iSuspendThread(int thread) __asm__("func_00115328");
int _iSuspendThread__as_iSuspendThread(int thread) __asm__("iSuspendThread");

int _iWakeupThread(int thread);
int _iSuspendThread__as_iSuspendThread(int thread);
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

int InitThread(void);

int iWakeupThread(int thread);

int iRotateThreadReadyQueue(int priority);


// src: DW4 src/sony/libkernl/thread.c iSuspendThread
int iSuspendThread(int thread) {
    int self = iGetThreadId();
    int i;
    if (self != thread) return _iSuspendThread__as_iSuspendThread(thread);
    if ((unsigned int)self >= 256 || topId == 0) return -1;
    i = topArg.writeIndex & (TOP_THREAD_REQUESTS - 1);
    topArg.writeIndex = i + 1;
    topArg.entries[i].command = THREAD_REQUEST_SUSPEND;
    topArg.entries[i].arg = self;
    iSignalSema(topSema);
    return self;
}

int _DelayThreadHandler(int id, int scheduled, int actual, void *sema);

int DelayThread(u_int usec);

int _DelayThreadHandler(int id, int scheduled, int actual, void *sema);
