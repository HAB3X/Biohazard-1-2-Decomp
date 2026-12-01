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


extern char D_0021A598[];
// src: DW4 src/sony/libkernl/thread.c topThread
void topThread(ThreadRequestQueue *queue) {
    int i;
    for (;;) {
        WaitSema(topSema);
        i = queue->readIndex & (TOP_THREAD_REQUESTS - 1);
        queue->readIndex = i + 1;
        switch (queue->entries[i].command) {
        case THREAD_REQUEST_WAKEUP:
            WakeupThread(queue->entries[i].arg);
            break;
        case THREAD_REQUEST_ROTATE_READY_QUEUE:
            RotateThreadReadyQueue(queue->entries[i].arg);
            break;
        case THREAD_REQUEST_SUSPEND:
            SuspendThread(queue->entries[i].arg);
            break;
        default:
            kprintf(D_0021A598 /* "## internel error in libkernl.a!\n" */);
            break;
        }
    }
}

int InitThread(void);

int iWakeupThread(int thread);

int iRotateThreadReadyQueue(int priority);

int iSuspendThread(int thread);

int _DelayThreadHandler(int id, int scheduled, int actual, void *sema);

int DelayThread(u_int usec);

int _DelayThreadHandler(int id, int scheduled, int actual, void *sema);
