// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dtr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/dtr.h"
#include "sf3/private/libadxe/dtx.h"
#include "sf3/private/libadxe/structs.h"

#include "sf3/cri_xpts.h"
#include "sf3/sj.h"
#include "sf3/eekernel.h"
#include "sf3/sif.h"

#include "sf3/string.h"

#define DTR_MAX_OBJ 32

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern Char8* dtr_build;
extern Sint32 dtr_init_cnt;
extern DTR_OBJ dtr_obj[DTR_MAX_OBJ];

void DTR_ExecHndl(DTR dtr);

Sint32 DTR_GetStat(DTR dtr);

void DTR_ExecServer();




extern char D_00225188[];
// src: SF3 src/anniversary/cri/libadxe/dtr.c DTR_Create
DTR DTR_Create(SJ sj, SJ arg1) {
    DTR dtr;
    Sint32 i;

    SJCRS_Lock();

    for (i = 0; i < DTR_MAX_OBJ; i++) {
        dtr = &dtr_obj[i];

        if (dtr->unk0 == 0) {
            break;
        }
    }

    if (i == DTR_MAX_OBJ) {
        scePrintf(D_00225188 /* "i:%d DTR_MAX_OBJ:%d\n" */, i, DTR_MAX_OBJ);
        dtr = NULL;
    } else {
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

void DTR_Destroy(DTR dtr);

void DTR_Start(DTR dtr);

void DTR_Stop(DTR dtr);
