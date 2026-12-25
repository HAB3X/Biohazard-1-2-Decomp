// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > thread_0_iWakeupThread.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define TOP_THREAD_REQUESTS 512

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

int iWakeupThread(int thread) __asm__("interrupt_wakeup_thread_or_defer_current_thread_candidate");

int _iWakeupThread__as_iWakeupThread(int thread) __asm__("iWakeupThread");

int _iWakeupThread__as_iWakeupThread(int thread);

extern int topId;

extern int topSema;

extern ThreadRequestQueue topArg;

/* Asks the console which job was running when the interruption broke in. One request to the console's built-in
   program (request -47, written in the processor's own instructions). Out: the job's number.
   iWakeupThread calls it.
   Name: Sony's, from Digimon World 4's decomp (its thread.c).
   Games: Both games.
   Versions: Japanese. */
static inline int iGetThreadId(void)  {
    int thread;
    __asm__("li $3,-47\n\tsyscall\n\tmove %0,$2" : "=r"(thread) : : "$2", "$3", "memory");
    return thread;
}

/* Called from an interruption handler (code that runs the moment hardware breaks in) to wake a sleeping job. Any other
   job is woken on the spot. For the job that was broken into, a note is left for the helper job (see InitThread).
   In: `thread`, the job's number. Out: the job's number, or -1 when the number is bad or there is no helper job.
   The request link (_request_call), the sound library (adxm_iWakeupThread) and two alarm functions
   (wake_thread_on_alarm, al_cbfunc) call it from inside interruption handlers.
   Name: Sony's iWakeupThread, from Digimon World 4's decomp; the __asm__ line near the top links it under a fan's label
   (interrupt_wakeup_thread_or_defer_current_thread_candidate), and Sony's name goes to the console request it makes.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/thread.c iWakeupThread
int iWakeupThread(int thread)  {
    /* Which job did the signal break into? */
    int self = iGetThreadId();
    int i;
    /* Step 1. A different job: wake it now. */
    if (self != thread) return _iWakeupThread__as_iWakeupThread(thread);
    /* Step 2. The same job: check, then leave a note for the helper job. */
    if ((unsigned int)self >= 256 || topId == 0) return -1;
    i = topArg.writeIndex & (TOP_THREAD_REQUESTS - 1);
    topArg.writeIndex = i + 1;
    topArg.entries[i].command = THREAD_REQUEST_WAKEUP;
    topArg.entries[i].arg = self;
    /* Step 3. Wake the helper job. */
    iSignalSema(topSema);
    return self;
}
