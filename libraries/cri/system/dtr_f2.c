// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* FILE 2 ONLY | libraries > cri > system > dtr_f2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dtr.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/dtr_2.h"
#include "cri/structs_2.h"
#include "cri/cri_xpts.h"
#include "cri/sj_3.h"
#include "cri/eekernel_7.h"
#include "cri/string_5.h"
#define DTR_MAX_OBJ 32

extern DTR_OBJ dtr_obj[DTR_MAX_OBJ];

extern char D_00225188[];

/* Makes a "transfer": a worker that carries sound data from the main processor's memory to the second processor, which
   plays the sound. (This is part of CRI's sound and movie library; the game's music and voices go through it.) In:
   `sj`, the pipe the data comes from; `sjd`, the pipe on the second processor's side it goes to. Out: the transfer,
   or 0 when all 32 records are in use.
   Name: CRI's, from Monster Hunter's symbol list.
   The sound output (PS2RNA_Create) makes one per sound channel when the game sets up its sound.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtr.c DTR_Create
DTR DTR_Create(SJ sj, SJ sjd)  {
    DTR dtr;
    Sint32 i;

    SJCRS_Lock();

    /* Step 1. With the library's lock held, find a transfer record that is not in use. */
    for (i = 0; i < DTR_MAX_OBJ; i++) {
        dtr = &dtr_obj[i];

        if (dtr->used == 0) {
            break;
        }
    }

    /* Step 2. None free: say so on the developers' console. */
    if (i == DTR_MAX_OBJ) {
        scePrintf(D_00225188 /* "i:%d DTR_MAX_OBJ:%d\n" */, i, DTR_MAX_OBJ);
        dtr = NULL;
    } else {
        /* Step 3. Clear the record and set it up: the two pipes, copies in whole blocks of 64 bytes (0x40), data
           taken from the source's line 1 (data) into the destination's line 0 (free room), not copying yet. */
        memset(dtr, 0, sizeof(DTR_OBJ));
        dtr->stat = 0;
        dtr->unit = 0x40;
        dtr->sjs = sj;
        dtr->sjd = sjd;
        dtr->transfer = 0;
        dtr->srclin = 1;
        dtr->used = 1;
        dtr->dstlin = 0;
    }

    SJCRS_Unlock();
    return dtr;
}
