// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define RNACRS_Lock SJCRS_BeginSvr
#define RNACRS_Unlock SJCRS_EndSvr
#include "sf3/private/libadxe/structs_ob.h" /* Outbreak's layout */
#include "sf3/common.h"
#include "sf3/private/libadxe/dtr.h"
#include "sf3/private/libadxe/dtx.h"
#include "sf3/private/libadxe/ps2_rna.h"
#include "sf3/private/libadxe/rna_crs.h"
#include "sf3/private/libadxe/sjr_clt.h"
#include "sf3/private/libadxe/sjx.h"
#include "sf3/private/libadxe/structs.h"
#include "sf3/cri_adxt.h"
#include "sf3/eekernel.h"
#include "sf3/sifdev.h"
#include "sf3/string.h"
#define PS2RNA_MAX_OBJ 16

extern ADXRNA_OBJ ps2rna_obj[PS2RNA_MAX_OBJ];

extern ;

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetTransSw
void PS2RNA_SetTransSw(ADXRNA rna, Sint32 sw)  {
    Sint32 i;
    Sint32 v1;

    rna->unk5C = sw;
    v1 = rna->num_chan;

    if (sw == 1) {
        return;
    }

    for (i = 0; i < v1; i++) {
        DTR_Stop(rna->dtr[i]);
        rna->unk5D = 1;
        rna->unk5C = 0;
    }
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetPlaySw
void PS2RNA_SetPlaySw(ADXRNA rna, Sint32 sw)  {
    rna->unk30 = sw;
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetDiscardSw
void PS2RNA_SetDiscardSw(ADXRNA rna, Sint32 sw)  {
    rna->unk5F = sw;
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_ExecHndl
void PS2RNA_ExecHndl(ADXRNA rna)  {
    SJCK chunk;
    Sint32 var_s2;
    Sint32 i;

    if (rna->unk5C != 1) {
        return;
    }

    var_s2 = 0;

    for (i = 0; i < rna->num_chan; i++) {
        if (DTR_GetStat(rna->dtr[i]) == 1) {
            continue;
        }

        if (SJ_GetNumData(rna->psj[i]->unk8, 0) != rna->unk2C) {
            continue;
        }

        var_s2 += 1;
    }

    if (var_s2 != rna->num_chan) {
        return;
    }

    i = 0;

    if (var_s2 <= 0) {
        return;
    }

    for (i = 0; i < rna->num_chan; i++) {
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);
        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);

        if (chunk.len != rna->unk2C) {
            while (1) {}
        }

        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        rna->unk5F = 0;
        DTR_Start(rna->dtr[i]);
    }
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_ExecServer
void PS2RNA_ExecServer()  {
    ADXRNA rna;
    Sint32 i;

    RNACRS_Lock();

    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];

        if (rna->used == 1) {
            PS2RNA_ExecHndl(rna);
        }
    }

    RNACRS_Unlock();
    DTR_ExecServer();
    SJX_ExecServer();
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetNumChan
void PS2RNA_SetNumChan(ADXRNA rna, Sint32 num_chan)  {
    rna->num_chan = num_chan;
}

extern char D_0021F540[];

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetSfreq
void PS2RNA_SetSfreq(ADXRNA rna, Sint32 sfreq)  {
    if ((ADXT_MAX_SFREQ % sfreq) != 0) {
        scePrintf(D_0021F540 /* "sampling frequency=%d[Hz]\n" */, sfreq);
        while (1) {}
    }

    if ((sfreq != ADXT_MAX_SFREQ) && ((ADXT_MAX_SFREQ / sfreq) % 2) != 0) {
        scePrintf(D_0021F540 /* "sampling frequency=%d[Hz]\n" */, sfreq);
        while (1) {}
    }

    rna->sfreq = sfreq;
}

extern char D_0021F518[];
extern char D_0021F590[];
void scePrintf(const char *fmt, ...);

void PS2RNA_SetStartSmpl(void) {
    scePrintf(D_0021F518);
}

int PS2RNA_GetStartSmpl(void) {
    scePrintf(D_0021F590);
    return 0;
}

/* Keeps a volume in -999..0 at +0x30. */
void func_0013ED78(void *rna, int vol) {
    if (vol > 0) {
        vol = 0;
    }
    if (vol < -999) {
        vol = -999;
    }
    *(int *)((char *)rna + 0x30) = vol;
}

int func_0013EE30(void *rna, int n) {
    return *(int *)((char *)rna + n * 4 + 0x38);
}

int PS2RNA_GetBitPerSmpl(void) {
    return 16;
}

int PS2RNA_GetSjUni(char *rna, int n) {
    int **sj = (int **)(rna + n * 4);

    return sj[2][2];
}

int PS2RNA_GetSjRmt(char *rna, int n) {
    int **sj = (int **)(rna + n * 4);

    return sj[2][1];
}
