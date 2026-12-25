// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > thread_0_topThread.c */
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

int RotateThreadReadyQueue(int priority);

extern int topSema;

extern char D_0021A598[];

/* The helper job's whole life (see InitThread): sleep until an interruption handler leaves a note, carry the note out,
   sleep again. It never returns.
   In: `queue`, the list of notes.
   InitThread starts it as the helper job at start-up.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/thread.c topThread
void topThread(ThreadRequestQueue *queue)  {
    int i;
    for (;;) {
        /* Step 1. Sleep until there is a note. */
        WaitSema(topSema);
        /* Step 2. Take the next note from the list. */
        i = queue->readIndex & (TOP_THREAD_REQUESTS - 1);
        queue->readIndex = i + 1;
        /* Step 3. Do what it says: wake a job, give the next job of a priority its turn, or pause a job. Anything else
           is a fault in the library; print a message for developers. */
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
