// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tty_0_sceTtyInit.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tty.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

typedef unsigned char u_char;

#define DECI2_NODE_EE 'E'
#define DECI2_NODE_HOST 'H'
#define PROTO_TTYP 0x210
#define TTY_BUFSZ 320
#define TTY_MAX_DATA 256
#define TTY_QUEUE_SIZE 256
#define UNCACHED(p) ((u_char *)((u_int)(p) | 0x20000000))

typedef struct {
    unsigned short len;
    unsigned short rsvd;
    unsigned short proto;
    unsigned char source;
    unsigned char destination;
} sceDeci2Hdr;

typedef struct {
    sceDeci2Hdr hdr;
    u_int reserved;
    char data[TTY_MAX_DATA];
} TtyPacket;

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

Queue *QueueInit(int size);

void sceTtyHandler(int event, int param, TtyInfo *ti);

extern TtyInfo tinfo;

extern u_char wbuf[TTY_BUFSZ];

extern u_char rbuf[TTY_BUFSZ];

Queue *QueueInit(int size);

void sceTtyHandler(int event, int param, TtyInfo *ti);

/* Opens the debug text channel on the developer's cable. The C library's write and read call it on first use. Out: 1
   when open, 0 when there is no cable to open it on.
   The C library's read and write (glue.c) call it the first time debug text goes in or out.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/tty.c sceTtyInit
int sceTtyInit(void)  {
    TtyPacket *packet;

    /* Step 1. Empty the processor's fast copy of memory, then ask for the channel. */
    FlushCache(0);
    if ((tinfo.s = sceDeci2Open(PROTO_TTYP, &tinfo, (void *)sceTtyHandler)) < 0) {
        return 0;
    }
    /* Step 2. Nothing waiting in either direction; set where arriving and departing text are kept. */
    tinfo.writing = 0;
    tinfo.wlen = 0;
    tinfo.rlen = 0;
    tinfo.rptr = UNCACHED(rbuf);
    tinfo.wptr = UNCACHED(wbuf);
    /* Step 3. Fill in the fixed part of every outgoing message: this channel, from the game, to the developer's PC. */
    packet = (TtyPacket *)tinfo.wptr;
    packet->hdr.proto = PROTO_TTYP;
    packet->hdr.source = DECI2_NODE_EE;
    packet->hdr.destination = DECI2_NODE_HOST;
    packet->hdr.rsvd = 0;
    packet->reserved = 0;
    /* Step 4. Set up the waiting line for typed text. */
    tinfo.queue = QueueInit(TTY_QUEUE_SIZE);
    return 1;
}
