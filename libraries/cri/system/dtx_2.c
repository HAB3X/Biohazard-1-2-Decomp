// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > system > dtx_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dtx.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define dtx_rpc_rcv_buf dtx_rbuf
#define dtx_rpc_snd_buf dtx_sbuf
#include "cri/common_11.h"
#include "cri/dtx_2.h"
#include "cri/structs_2.h"
#include "cri/svm_2.h"
#include "cri/eekernel_7.h"
#include "cri/sif_3.h"
#include "cri/sifrpc.h"
#include "cri/stdio_4.h"
#include "cri/string_5.h"
#define DTX_MAX_OBJ 8

/* the number the two processors know this service by */
Sint32 dtx_rpc_id __attribute__((section(".data.dtx_rpc_id"))) = 0x90000200;

extern intptr_t dtx_rpc_rcv_buf[64];

extern intptr_t dtx_rpc_snd_buf[64];

void DTX_ExecServer();

DTX_OBJ dtx_clnt[DTX_MAX_OBJ] __attribute__((section(".data.dtx_clnt"))) = {0};

/* Not used by this program. It has the size of the table above and follows it, so it is probably the library's table of
   server links, which only the second processor needs. Its name is a guess. */
DTX_OBJ dtx_svr[DTX_MAX_OBJ] __attribute__((section(".data.dtx_svr"))) = {0};

extern sceSifClientData dtx_cd;

extern Sint32 dtx_init_cnt;

void* dtx_create_rmt(Sint32 id, void* eewk, void* iopwk, Sint32 wklen);

void dtx_def_rcvcbf(void* arg0, void* arg1, Sint32 arg2);

void dtx_def_sndcbf(void* arg0, void* arg1, Sint32 arg2);

const char D_0021E5E8[] = "eewk is not alignment 64 byte\n";

const char D_0021E608[] = "iopwk is not alignment 32 byte\n";

const char D_0021E628[] = "wklen=%d is not 64*N\n";

const char D_0021E640[] = "illeagal ID (%d) \n";

const char D_0021E658[] = "DTX_Create: can't create DTX of server\n";

/* Makes a message link between the two processors. Each side has a block of work memory; messages are written into one
   and copied across to the other. In: `id`, the link's number, 0 to 7; `eewk`, `iopwk`, the work memory on this side
   and on the second processor's; `wklen`, its size in bytes (a whole number of 64 bytes). Out: the link, or 0 when a
   value is wrong, the number is taken, or the second processor could not make its half.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the sound output starts (PS2RNA_Init) and when the pipe
   links start (SJX_Init).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_Create
DTX DTX_Create(Sint32 id, void* eewk, void* iopwk, Sint32 wklen)  {
    DTX dtx;

    /* Step 1. Check the values: this side's memory on a 64-byte boundary, the other side's on a 32-byte one, the size
       a multiple of 64, the number in range and free. */
    if ((uintptr_t)eewk & 0x3F) {
        scePrintf(D_0021E5E8 /* "eewk is not alignment 64 byte\n" */);
        return NULL;
    }

    if ((uintptr_t)iopwk & 0x1F) {
        scePrintf(D_0021E608 /* "iopwk is not alignment 32 byte\n" */);
        return NULL;
    }

    if (wklen & 0x3F) {
        scePrintf(D_0021E628 /* "wklen=%d is not 64*N\n" */, wklen);
        return NULL;
    }

    if ((uintptr_t)id >= DTX_MAX_OBJ) {
        scePrintf(D_0021E640 /* "illeagal ID (%d) \n" */, id);
        return NULL;
    }

    dtx = &dtx_clnt[id];

    if (dtx->used != 0) {
        return NULL;
    }

    /* Step 2. Ask the second processor to make its half. */
    dtx->server = dtx_create_rmt(id, eewk, iopwk, wklen);

    if (dtx->server == NULL) {
        scePrintf(D_0021E658 /* "DTX_Create: can't create DTX of server\n" */);
        return NULL;
    }

    /* Step 3. Fill in the record: the sizes, the two memories, nothing sent yet. */
    dtx->size = wklen - 0x40;
    dtx->wklen = wklen;
    dtx->iopwk = iopwk;
    dtx->peer = ((uintptr_t)eewk + dtx->size) | 0x20000000;
    dtx->count = 0;
    dtx->eewk = eewk;
    dtx->state = 0;
    /* Step 4. Clear this side's memory and make sure the processor's fast copy of it holds nothing stale. */
    memset(eewk, 0, dtx->size);
    SyncDCache(dtx->eewk, dtx->eewk + dtx->size + 0x3F);
    InvalidDCache(dtx->eewk, dtx->eewk + dtx->size + 0x3F);
    /* Step 5. Start with the stand-in functions, and mark the link as in use. */
    dtx->rcvcbf = dtx_def_rcvcbf;
    dtx->sndcbf = dtx_def_sndcbf;
    dtx->rcvcbf_obj = NULL;
    dtx->sndcbf_obj = NULL;
    dtx->flag = 1;
    dtx->used = 1;

    return dtx;
}

void DTX_Destroy(DTX dtx);

/* Sets the function a message link calls when a message has arrived, and a value handed to it.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the sound output and the pipe links start.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_SetRcvCbf
void DTX_SetRcvCbf(DTX dtx, RcvCbf func, void* object)  {
    dtx->rcvcbf = func;
    dtx->rcvcbf_obj = object;
}

/* Sets the function a message link calls to fill in the next message to send, and a value handed to it.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the sound output and the pipe links start.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_SetSndCbf
void DTX_SetSndCbf(DTX dtx, SndCbf func, void* object)  {
    dtx->sndcbf = func;
    dtx->sndcbf_obj = object;
}

void DTX_ExecHndl(DTX dtx);

const char D_0021E680[] = "E0092101: DTX_Init bind errr\n";

/* Starts the message-link part of the library. The first caller connects to the matching service on the second
   processor, trying again after a short pause until the service is there; later callers are only counted. If the call
   to connect fails, it prints a message ("E0092101: DTX_Init bind errr") and halts the game for good.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the sound output starts (PS2RNA_Init); a halt here
   stops the game before the title screen.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_Init
void DTX_Init()  {
    Sint32 x;
    Sint32 y;

    if (dtx_init_cnt == 0) {
        while (1) {
            if (sceSifBindRpc(&dtx_cd, dtx_rpc_id, 0) < 0) {
                scePrintf(D_0021E680 /* "E0092101: DTX_Init bind errr\n" */);
                while (1) {}
            }

            if (dtx_cd.serve != NULL) {
                break;
            }

            y = -1;
            x = 0xFFFF;

            while (x != y) {
                x -= 4;
            }
        }
    }

    dtx_init_cnt += 1;
}

/* Counts one user of the message-link part out. When the last one leaves, every link still in use is ended.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the sound output shuts down (PS2RNA_Finish).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_Finish
void DTX_Finish()  {
    DTX dtx;
    s32 i;

    dtx_init_cnt -= 1;

    if (dtx_init_cnt != 0) {
        return;
    }

    for (i = 0; i < DTX_MAX_OBJ; i++) {
        dtx = &dtx_clnt[i];

        if (dtx->used == 1) {
            DTX_Destroy(dtx);
        }
    }
}

/* Calls one of the user functions on the second processor and waits for its answer. In: `call_id`, which function;
   `snd_buf`, `snd_buf_len`, the values to send and how many; `rcv_buf`, `rcv_buf_len`, where to put the answer and how
   many values it holds (each value is 4 bytes). Out: the first value of the answer.
   Name: CRI's, from Monster Hunter's symbol list. The sound output uses it for each command to the second processor,
   such as when it starts, stops or sets up sound.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_CallUrpc
intptr_t DTX_CallUrpc(Uint32 call_id, intptr_t* snd_buf, Sint32 snd_buf_len, intptr_t* rcv_buf, Sint32 rcv_buf_len)  {
    Sint32 i;

    /* With the library's lock held: copy the values into the shared send area, make the call, and copy the answer
       out. */
    SVM_Lock();

    for (i = 0; i < snd_buf_len; i++) {
        dtx_rpc_snd_buf[i] = snd_buf[i];
    }

    sceSifCallRpc(&dtx_cd,
                  call_id + 0x400,
                  0,
                  dtx_rpc_snd_buf,
                  snd_buf_len * sizeof(intptr_t),
                  dtx_rpc_rcv_buf,
                  rcv_buf_len * sizeof(intptr_t),
                  0,
                  0);

    for (i = 0; i < rcv_buf_len; i++) {
        rcv_buf[i] = dtx_rpc_rcv_buf[i];
    }

    SVM_Unlock();
    return dtx_rpc_rcv_buf[0];
}

/* Does one round of work for every message link in use, with the library's lock held.
   Name: CRI's, from Monster Hunter's symbol list. The sound output's regular work and the pipe links call it, many
   times a second while the game runs.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtx.c DTX_ExecServer
void DTX_ExecServer()  {
    DTX dtx;
    Sint32 i;

    SJCRS_Lock();

    for (i = 0; i < DTX_MAX_OBJ; i++) {
        dtx = &dtx_clnt[i];

        if (dtx->used == 1) {
            DTX_ExecHndl(dtx);
        }
    }

    SJCRS_Unlock();
}

extern Sint32 dtx_init_cnt;



extern sceSifClientData dtx_cd;
