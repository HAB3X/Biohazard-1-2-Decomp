// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > dtx.c */
/* CRI DTX: blocks of data passed back and forth between the main processor and the IOP (the second processor, which
   runs the sound and the disc); the calls that make and end a message link. The game's sound and stream code (ADX,
   SJX) makes its links with DTX_Create when it starts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define dtx_rpc_client dtx_cd
#include "cri/stdio_2.h"
#include "cri/string_2.h"
#include "cri/dtx.h"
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

extern int dtx_def_rcvcbf_cnt;
extern int dtx_def_sndcbf_cnt;
extern sceSifClientData dtx_rpc_client;
extern int dtx_sbuf[64];
extern int dtx_rbuf[64];
extern char Hello_from_EE_d[];

/* Asks the second processor to make its half of a message link. In: `id`, the link's number; `eewk`, `iopwk`, the work
   memory on each side; `wklen`, its size in bytes. Out: the number the second processor gives its half (DTX_Destroy
   hands it back to end the link).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   DTX_Create calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c dtx_create_rmt
int dtx_create_rmt(unsigned int id, char *eewk, int iopwk, int wklen) {
    dtx_sbuf[0] = id;
    dtx_sbuf[1] = (int)eewk;
    dtx_sbuf[2] = iopwk;
    dtx_sbuf[3] = wklen;
    /* Remote call 2, "make a link": send the four words (16 bytes) and get one word (4 bytes) back. */
    sceSifCallRpc(&dtx_rpc_client, 2, 0, dtx_sbuf, 0x10, dtx_rbuf, 4, 0, 0);
    return dtx_rbuf[0];
}

/* Asks the second processor to end its half of a message link. In: `server`, its number for it.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   DTX_Destroy calls it when the game ends a link.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c dtx_destroy_rmt
void dtx_destroy_rmt(int server) {
    dtx_sbuf[0] = server;
    /* Remote call 3, "end a link": send one word (4 bytes), get nothing back. */
    sceSifCallRpc(&dtx_rpc_client, 3, 0, dtx_sbuf, 4, dtx_rbuf, 0, 0, 0);
}

/* Stands in as a message link's "message arrived" function until the game sets one: it only counts the calls.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c dtx_def_rcvcbf
void dtx_def_rcvcbf(void *obj, void *buf, int size) {
    dtx_def_rcvcbf_cnt++;
}

/* Stands in as a message link's "fill in a message" function until the game sets one: it fills the block with the
   test byte 0xAA, then writes the greeting "Hello from EE (n)" at its start, n being a running count.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   A message link uses it until the game sets its own; no code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c dtx_def_sndcbf
void dtx_def_sndcbf(void *obj, void *buf, int size) {
    int i;
    for (i = 0; i < size; i++) {
        ((char *)buf)[i] = 0xAA;
    }
    sprintf(buf, Hello_from_EE_d, dtx_def_sndcbf_cnt);
    dtx_def_sndcbf_cnt++;
}

/* Takes the game's "arrived" and "fill in" functions out of a message link, so no more messages reach the game.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   No code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c DTX_Close
void DTX_Close(DtxObj *dtx) {
    dtx->recv = 0;
    dtx->recv_obj = 0;
    dtx->send = 0;
    dtx->send_obj = 0;
}

/* Ends a message link: waits until it is not waiting for an answer (state 1), ends the second processor's half,
   and clears the record. The stream code calls it when it shuts (SJX_Finish).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c DTX_Destroy
void DTX_Destroy(DtxObj *dtx) {
    dtx->flag = 0;
    while (dtx->state == 1) {
        DTX_ExecServer();
    }
    dtx_destroy_rmt(dtx->server);
    memset(dtx, 0, sizeof(DtxObj));
}

typedef void (*DtxUrpcFn)(void *obj, int *data, int nwords);
DtxUrpcFn dtx_urpc_fn[64] = {0};
int dtx_urpc_obj[64] = {0};
void SJCRS_Lock(void);
void SJCRS_Unlock(void);

/* Answers calls that come from the second processor about message links. In: `command`, what is asked: 0 and 1
   nothing, 2 make a link, 3 end one, 1,024 to 1,087 (0x400 and up) one of 64 functions the game registered;
   `buf`, `size`, the call's values (`size` in bytes). Out: `buf`, which carries the answer back.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Runs on the main processor each time the second processor makes such a call.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtx.c dtx_rpc_func
void *dtx_rpc_func(unsigned int command, void *buf, int size) {
    int *data = buf;

    /* Hold the stream lock (SJCRS_Lock) so no other job changes the links meanwhile. */
    SJCRS_Lock();
    switch (command) {
    case 0:
    case 1:
        break;
    case 2:
        data[0] = (int)DTX_Create(data[0], (char *)data[1], data[2], data[3]);
        break;
    case 3:
        DTX_Destroy((DtxObj *)data[0]);
        break;
    default:
        /* A registered function: call it with its object and the values as 4-byte words. */
        if (command - 0x400 < 64 && dtx_urpc_fn[command - 0x400] != 0) {
            dtx_urpc_fn[command - 0x400]((void *)dtx_urpc_obj[command - 0x400], data, (unsigned int)size / 4);
        }
        break;
    }
    SJCRS_Unlock();
    return data;
}
