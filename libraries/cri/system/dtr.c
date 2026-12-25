// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > dtr.c */
/* CRI DTR (transfers): copies sound data from a pipe in the main processor's memory to a pipe in the second
   processor's (the IOP, which plays the sound), with the console's memory copier (DMA).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXMSG_PrintErr scePrintf /* the donor's message printer is Sony's scePrintf in Outbreak */
#include "cri/string_2.h"
#include "cri/dtr.h"
#include "sdk/libkernl.h"
#include "sdk/sif.h"

struct DtrObj {
    signed char used;       /* 0x00 */
    signed char stat;       /* 0x01 */
    signed char transfer;   /* 0x02 */
    char rsv;               /* 0x03 */
    SfdSj *sjs;             /* 0x04 */
    SfdSj *sjd;             /* 0x08 */
    SfdSjChunk cks;         /* 0x0c */
    SfdSjChunk ckd;         /* 0x14 */
    sceSifDmaData dma;      /* 0x1c */
    unsigned int dmaid;     /* 0x2c */
    int srclin;             /* 0x30 */
    int dstlin;             /* 0x34 */
    int unit;               /* 0x38 */
    int total;              /* 0x3c */
};

extern int dtr_init_cnt;
DtrObj dtr_obj[32] = {0};

/* Says whether a transfer is switched on. Out: 1 while it is, 0 when stopped.
   Name: CRI's, from Monster Hunter's symbol list.
   The sound output's regular work (PS2RNA_ExecHndl) asks it for each sound channel.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtr.c DTR_GetStat
signed char DTR_GetStat(DtrObj *dtr) {
    return dtr->stat;
}

extern char D_0021E560[];
extern char D_0021E578[];

/* Starts the transfer part of the library. The first caller clears all 32 transfer records; later callers are only
   counted. On the way in and out it prints a line for developers ("DTR_Init: in", "DTR_Init: out").
   Name: CRI's, from Monster Hunter's symbol list.
   No caller found in the C code.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtr.c DTR_Init
void DTR_Init(void) {
    ADXMSG_PrintErr(D_0021E560 /* "DTR_Init: in (%d)\n" */, dtr_init_cnt);
    if (dtr_init_cnt == 0) {
        memset(dtr_obj, 0, sizeof(dtr_obj));
    }
    dtr_init_cnt++;
    ADXMSG_PrintErr(D_0021E578 /* "DTR_Init: out\n" */);
}

/* Counts one user of the transfer part of the library out. Unlike DTR_Init it clears nothing, even when the count
   reaches 0.
   Name: CRI's, from Monster Hunter's symbol list.
   No caller found in the C code.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtr.c DTR_Finish
void DTR_Finish(void) {
    dtr_init_cnt--;
}

/* Gives a transfer record back, so it can be used again. It holds the library's lock (it stops two parts working on
   the records at once) while it does.
   Name: CRI's, from Monster Hunter's symbol list.
   The sound output calls it when it lets a channel go.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtr.c DTR_Destroy
void DTR_Destroy(DtrObj *dtr) {
    SJCRS_Lock();
    dtr->used = 0;
    SJCRS_Unlock();
}

/* Switches a transfer on, with its count of bytes copied set to 0.
   Name: CRI's, from Monster Hunter's symbol list.
   The sound output's regular work (PS2RNA_ExecHndl) calls it to switch a channel's transfer on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtr.c DTR_Start
void DTR_Start(DtrObj *dtr) {
    dtr->total = 0;
    dtr->stat = 1;
}

/* Switches a transfer off. If a copy is in flight it waits for the copier to finish, then hands both pieces of memory
   back to their pipes: the source's as free room, the destination's as data.
   Name: CRI's, from Monster Hunter's symbol list.
   PS2RNA_SetTransSw calls it when the sound output's transfers are switched off.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/dtr.c DTR_Stop
void DTR_Stop(DtrObj *dtr) {
    dtr->stat = 0;
    if (dtr->transfer == 1) {
        /* Wait: the copier's status for this copy stays 0 or above until the copy is done. */
        while (sceSifDmaStat(dtr->dmaid) >= 0) {
        }
        dtr->sjs->vtbl->putChunk(dtr->sjs, SJ_LIN_FREE, &dtr->cks);
        dtr->cks.data = 0;
        dtr->cks.len = 0;
        dtr->sjd->vtbl->putChunk(dtr->sjd, SJ_LIN_DATA, &dtr->ckd);
        dtr->ckd.data = 0;
        dtr->ckd.len = 0;
        dtr->total += dtr->cks.len; /* @bug: the length has just been set to 0 */
        dtr->transfer = 0;
    }
}
