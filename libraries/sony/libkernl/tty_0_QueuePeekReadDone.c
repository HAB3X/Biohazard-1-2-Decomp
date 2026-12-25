// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tty_0_QueuePeekReadDone.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tty.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"
#define TTY_QUEUE_SIZE 256

typedef struct {
    int size;
    volatile int count;
    char *rp;
    char *wp;
    char buf[TTY_QUEUE_SIZE];
} Queue;

void QueuePeekReadDone(Queue *queue);

/* Marks one character as taken from a ring-shaped waiting line: one fewer waiting, and the "take from" place moves on,
   going back to the start at the end. In: `queue`, the line.
   sceTtyRead calls it after it takes typed debug text.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/tty.c QueuePeekReadDone
void QueuePeekReadDone(Queue *queue)  {
    queue->count--;
    if (++queue->rp == queue->buf + queue->size) {
        queue->rp = queue->buf;
    }
}
