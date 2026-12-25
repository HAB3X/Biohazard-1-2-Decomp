// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tty_0_sceTtyRead.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tty.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

typedef unsigned char u_char;

#define TTY_QUEUE_SIZE 256

typedef struct {
    int size;
    volatile int count;
    char *rp;
    char *wp;
    char buf[TTY_QUEUE_SIZE];
} Queue;

typedef struct {
    volatile int s;
    volatile u_int wlen;
    volatile u_int rlen;
    volatile int writing;
    u_char *wptr;
    u_char *rptr;
    Queue *queue;
} TtyInfo;

void QueuePeekReadDone(Queue *queue);

extern TtyInfo tinfo;

void QueuePeekReadDone(Queue *queue);

/* Reads what a developer types on the debug screen. In: `buf`, where to put it; `n`, the most characters. Out: how
   many were read. It returns at the end of a line or after `n` characters.
   The C library's read (glue.c) calls it for typed debug text.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/tty.c sceTtyRead
int sceTtyRead(char *buf, int n)  {
    int i;

    for (i = 0; i < n; i++) {
        /* Wait for a character to arrive, then take it from the waiting line. */
        while (tinfo.queue->count == 0) {
        }
        buf[i] = *tinfo.queue->rp;
        QueuePeekReadDone(tinfo.queue);
        /* A line end finishes the read. */
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}
