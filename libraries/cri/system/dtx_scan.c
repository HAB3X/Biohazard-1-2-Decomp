// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > dtx_scan.c */
/* CRI DTX: blocks of data passed back and forth between the main processor and the IOP; one step of a transfer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/dtx.h"
#include "sdk/libkernl.h"
#include "sdk/sif.h"

typedef struct DtxPeer {
    char pad0[60];
    int count;
} DtxPeer;

struct DtxObj {
    signed char used;       /* 0x00 */
    signed char state;      /* 0x01 */
    signed char flag;       /* 0x02 */
    char rsv;               /* 0x03 */
    int server;             /* 0x04 */
    int count;              /* 0x08 */
    char *eewk;             /* 0x0c */
    int size;               /* 0x10 */
    DtxPeer *peer;          /* 0x14 */
    int iopwk;              /* 0x18 */
    int wklen;              /* 0x1c */
    DtxCbf recv;            /* 0x20 */
    void *recv_obj;         /* 0x24 */
    DtxCbf send;            /* 0x28 */
    void *send_obj;         /* 0x2c */
    sceSifDmaData dma;      /* 0x30 */
    unsigned int dmaid;     /* 0x40 */
};

extern int dtx_exechndl_cnt;
extern DtxObj dtx_clnt[8];

/* Gives the message link with a given number. (A message link passes small blocks of commands and answers between the
   two processors.) In: `id`, 0 to 7. Out: the link, or 0 for a number out of range.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   No code calls it by name.
   Games: Both games; File 1 also has its own copy in DTX_Open_f1.c.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c DTX_Open
DtxObj *DTX_Open(unsigned int id) {
    if (id >= 8) {
        return 0;
    }
    return &dtx_clnt[id];
}

/* Does one round of work for a message link. A link works in turns: this side fills in a message and sends it across,
   then waits for the second processor's answer to come back into the same memory. In: `dtx`, the link.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   DTX_ExecServer calls it for every link in use, each time the sound and stream code does its regular work.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c DTX_ExecHndl
void DTX_ExecHndl(DtxObj *dtx) {
    dtx_exechndl_cnt++;
    /* Step 1. Waiting for an answer: the other side's counter shows when it has arrived. Throw away the processor's
       stale fast copy of the memory, hand the answer to the game's "arrived" function, and go back to rest. */
    if (dtx->state == 1) {
        if (dtx->count < dtx->peer->count) {
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            dtx->recv(dtx->recv_obj, dtx->eewk, dtx->size);
            dtx->count = dtx->peer->count;
            dtx->state = 0;
        }
    }
    /* Step 2. At rest, the link switched on, and sending allowed (dtx_send_sw, which the sound library's shut-down
       turns off while it works): have the game's function fill in the next message, count it, make sure the message is
       really in memory, and start the copy across. The fast copy is then thrown away up to 64 bytes past the
       message (the + 63). */
    if (dtx->state == 0 && dtx->flag == 1) {
        if (dtx_send_sw == 1) {
            dtx->send(dtx->send_obj, dtx->eewk, dtx->size);
            dtx->count++;
            dtx->peer->count = dtx->count;
            SyncDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size + 63);
            dtx->dma.data = (unsigned int)dtx->eewk & 0x0fffffff;
            dtx->dma.addr = dtx->iopwk;
            dtx->dma.size = dtx->wklen;
            dtx->dma.mode = 0;
            dtx->dmaid = sceSifSetDma(&dtx->dma, 1);
            dtx->state = 1;
        }
    }
}
