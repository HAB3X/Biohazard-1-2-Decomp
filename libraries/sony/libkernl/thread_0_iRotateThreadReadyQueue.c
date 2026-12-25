// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > thread_0_iRotateThreadReadyQueue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/thread.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define iRotateThreadReadyQueue enqueue_deferred_ready_queue_rotation_for_priority_below_128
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

extern int topId;

extern int topSema;

extern ThreadRequestQueue topArg;

/* Called from an interruption handler (code that runs the moment hardware breaks in) to give the next job of one
   priority its turn. The handler cannot do it on the spot, so it leaves a note for the helper job (see InitThread).
   In: `priority`, 0 to 127. Out: `priority`, or -1 for a bad priority or when there is no helper job.
   No code in either game calls it.
   Name: Sony's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/thread.c iRotateThreadReadyQueue
int iRotateThreadReadyQueue(int priority)  {
    int i;
    /* Step 1. Check the priority and that the helper job exists. */
    if ((unsigned int)priority >= 128 || topId == 0) return -1;
    /* Step 2. Write the note in the next place in the list of 512. */
    i = topArg.writeIndex & (TOP_THREAD_REQUESTS - 1);
    topArg.writeIndex = i + 1;
    topArg.entries[i].command = THREAD_REQUEST_ROTATE_READY_QUEUE;
    topArg.entries[i].arg = priority;
    /* Step 3. Wake the helper job. */
    iSignalSema(topSema);
    return priority;
}
