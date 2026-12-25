// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tty_0_QueuePeekWriteDone.c */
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

void QueuePeekWriteDone(Queue *queue);

/* Marks one character as added to a ring-shaped waiting line: one more waiting, and the "add at" place moves on, going
   back to the start at the end. In: `queue`, the line.
   sceTtyHandler calls it when typed debug text arrives.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/tty.c QueuePeekWriteDone
void QueuePeekWriteDone(Queue *queue)  {
    queue->count++;
    if (++queue->wp == queue->buf + queue->size) {
        queue->wp = queue->buf;
    }
}
