// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tty_0_sceTtyWrite.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tty.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

typedef unsigned char u_char;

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

extern TtyInfo tinfo;

extern u_char wbuf[TTY_BUFSZ];

/* Sends text to the developer's debug screen. In: `buf`, `n`, the text. Out: how many characters went, or -1 when a
   send is already under way or the cable refused.
   The C library's write (glue.c) calls it for printed debug text.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/tty.c sceTtyWrite
int sceTtyWrite(char *buf, int n)  {
    int written = 0;
    int datalen = 0;
    int intr;
    TtyPacket *packet;
    char *data;

    /* Step 1. One send at a time. */
    if (tinfo.writing) {
        return -1;
    }
    /* Step 2. With interruptions off, mark the channel busy and start a new message. */
    intr = DIntr();
    tinfo.writing = 1;
    tinfo.wptr = UNCACHED(wbuf);
    packet = (TtyPacket *)tinfo.wptr;
    data = packet->data;
    /* Step 3. Copy the text into the message, putting a "return" before each "new line", until the text or the
       message's room runs out. */
    while (n--) {
        if (*buf == '\n') {
            *data++ = '\r';
            datalen++;
            if (datalen >= TTY_MAX_DATA) {
                break;
            }
        }
        *data++ = *buf++;
        datalen++;
        written++;
        if (datalen >= TTY_MAX_DATA) {
            break;
        }
    }
    /* Step 4. Fill in the message's length and ask the cable for leave to send. Refused: free the channel and give up. */
    tinfo.wlen = sizeof(sceDeci2Hdr) + sizeof(u_int) + datalen;
    packet->hdr.len = tinfo.wlen;
    if (sceDeci2ReqSend(tinfo.s, packet->hdr.destination) < 0) {
        tinfo.writing = 0;
        if (intr) {
            EIntr();
        }
        return -1;
    }
    /* Step 5. Keep the cable working until sceTtyHandler says the send is finished. */
    while (tinfo.writing) {
        sceDeci2Poll(tinfo.s);
    }
    /* Step 6. Allow interruptions again, if they were allowed when we came in. */
    if (intr) {
        EIntr();
    }
    return written;
}
