// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > thread_0_InitThread.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _StartThread StartThread
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define TOP_THREAD_STACK_SIZE 1024
#define TOP_THREAD_REQUESTS 512

typedef struct {
    unsigned char command;
    unsigned char arg;
} ThreadRequest;

typedef struct {
    int readIndex;
    int writeIndex;
    ThreadRequest entries[TOP_THREAD_REQUESTS];
} ThreadRequestQueue;

extern int topId;

extern char stack[TOP_THREAD_STACK_SIZE];

extern int topSema;

extern ThreadRequestQueue topArg;

void topThread(ThreadRequestQueue *queue);

/* Makes the "helper job" that lets interruption handlers (code that runs the moment hardware breaks in) wake, pause or
   reorder the program's jobs. An interruption handler cannot always do those things itself, so it leaves a note and the
   helper job (topThread) carries it out. Runs once at start-up, from _InitSys.
   Out: the helper job's number, or -1 when it exists already or could not be made.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/thread.c InitThread
int InitThread(void)  {
    struct ThreadParam thread;
    struct SemaParam sema;
    /* Step 1. Already made: refuse. */
    if (topId > 0) return -1;
    /* Step 2. Make the counting lock the helper sleeps on. Each note left for it adds one to the count. */
    sema.initCount = 0;
    sema.maxCount = 255;
    topSema = CreateSema(&sema);
    if (topSema < 0) return -1;
    /* Step 3. Describe the helper job (its function, its own work area of memory for its notes and answers, top
       priority) and make it. On failure delete the lock. */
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
    /* Step 4. Empty the list of notes and start the helper. */
    topArg.readIndex = 0;
    topArg.writeIndex = 0;
    _StartThread(topId, &topArg);
    /* Step 5. Lower the calling job one step in priority, so the helper always runs first. */
    ChangeThreadPriority(GetThreadId(), 1);
    return topId;
}
