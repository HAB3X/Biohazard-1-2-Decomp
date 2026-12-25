// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjx_0_SJX_Init.c */
/* CRI joint exchange between the EE and the IOP (SJX): setting it up.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SJX_EEWK_SIZE 2256
#define SJX_DTX_WKLEN 2176
#define SJX_DTX_ID 0
#define SJX_ALIGN 64
#include "cri/sj.h"
#include "cri/string_2.h"
#include "cri/dtx.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"

enum SjxRpc {
    SJX_RPC_CREATE = 0,
    SJX_RPC_DESTROY = 1,
    SJX_RPC_START = 3
};

extern int sjx_init_cnt;
extern unsigned int sjx_eewk;
extern int sjx_iopheap;
extern unsigned int sjx_iopwk;
extern DtxObj *sjx_dtx;
extern int sjx_wklen;
char sjx_eewkbuf[SJX_EEWK_SIZE] = {0};
void sjx_rcvcbf(void *obj, void *buf, int size);
void sjx_sndcbf(void *obj, void *buf, int size);

extern char D_0021F778[];
extern char D_0021F7A8[];

/* Starts the pipe links. The first caller sets up the one message link they all share: work memory on both sides, the
   link itself, and the two functions that fill and empty its messages. If memory or the link cannot be had it prints a
   message and halts.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the sound output starts (PS2RNA_Init); a halt here
   stops the game before it starts.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjx.c SJX_Init
void SJX_Init(void) {
    if (sjx_init_cnt == 0) {
        /* Step 1. Clear this side's work memory and start it at the next address that is a whole number of 64 bytes
           from the start of memory (the message link needs that). */
        memset(sjx_eewkbuf, 0, sizeof(sjx_eewkbuf));
        DTX_Init();
        sjx_wklen = SJX_DTX_WKLEN;
        sjx_eewk = ((unsigned int)sjx_eewkbuf + SJX_ALIGN) & -SJX_ALIGN;
        /* Step 2. Get work memory on the second processor. */
        if (sjx_iopheap == 0) {
            sjx_iopheap = sceSifAllocIopHeap(SJX_EEWK_SIZE);
            if (sjx_iopheap == 0) {
                scePrintf(D_0021F778 /* "E0100301: SJX_Init can't allocate IOP Heap\n" */);
                for (;;) {
                }
            }
        }
        sjx_iopwk = (sjx_iopheap + SJX_ALIGN) & -SJX_ALIGN;
        /* Step 3. Make the message link and give it the pipe links' "fill in" and "arrived" functions. */
        sjx_dtx = DTX_Create(SJX_DTX_ID, (char *)sjx_eewk, sjx_iopwk, sjx_wklen);
        if (sjx_dtx == 0) {
            scePrintf(D_0021F7A8 /* "E0100302: SJX_Init can't create DTX\n" */);
            for (;;) {
            }
        }
        DTX_SetRcvCbf(sjx_dtx, sjx_rcvcbf, 0);
        DTX_SetSndCbf(sjx_dtx, sjx_sndcbf, 0);
        /* Step 4. Tell the second processor's half to start. */
        DTX_CallUrpc(SJX_RPC_START, 0, 0, 0, 0);
    }
    sjx_init_cnt++;
}
