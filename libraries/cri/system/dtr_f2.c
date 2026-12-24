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
   `sj`, the pipe the data comes from; `arg1`, the pipe on the second processor's side it goes to. Out: the transfer,
   or 0 when all 32 are in use.
   Games: File 2 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/dtr.c DTR_Create
DTR DTR_Create(SJ sj, SJ arg1)  {
    DTR dtr;
    Sint32 i;

    SJCRS_Lock();

    /* Step 1. With the library's lock held, find a transfer record that is not in use. */
    for (i = 0; i < DTR_MAX_OBJ; i++) {
        dtr = &dtr_obj[i];

        if (dtr->unk0 == 0) {
            break;
        }
    }

    /* Step 2. None free: say so on the developers' console. */
    if (i == DTR_MAX_OBJ) {
        scePrintf(D_00225188 /* "i:%d DTR_MAX_OBJ:%d\n" */, i, DTR_MAX_OBJ);
        dtr = NULL;
    } else {
        /* Step 3. Clear the record and set it up: the two pipes, blocks of 64 bytes, not copying yet. */
        memset(dtr, 0, sizeof(DTR_OBJ));
        dtr->unk1 = 0;
        dtr->unk38 = 0x40;
        dtr->unk4 = sj;
        dtr->unk8 = arg1;
        dtr->unk2 = 0;
        dtr->unk30 = 1;
        dtr->unk0 = 1;
        dtr->unk34 = 0;
    }

    SJCRS_Unlock();
    return dtr;
}
