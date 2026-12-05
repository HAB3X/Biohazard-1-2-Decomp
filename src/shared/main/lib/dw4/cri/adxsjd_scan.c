// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define adxsjd_objs adxsjd_obj
#include "dw4/cri/adxsjd_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/string.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/adxdcd.h"

extern AdxSjdObj adxsjd_objs[ADXSJD_MAX_OBJ];

short *adxsjd_get_wr(void *obj, int *offset, int *room, int *until_trap);

// src: DW4 src/cri/adxsjd.c ADXSJD_Finish
void ADXSJD_Finish(void)  {
    memset(adxsjd_objs, 0, sizeof(adxsjd_objs));
}

void adxsjd_clear(AdxSjdObj *sjd);

// src: DW4 src/cri/adxsjd.c ADXSJD_Create
AdxSjdObj *ADXSJD_Create(SfdSj *sji, int nch, SfdSj **sjo)  {
    AdxSjdObj *sjd;
    SfdSj *sj0;
    void *buf;
    int bsize;
    int xsize;
    int i;
    int ch;

    sj0 = sjo[0];
    for (i = 0; i < ADXSJD_MAX_OBJ; i++) {
        if (adxsjd_objs[i].used == 0) {
            break;
        }
    }
    if (i == ADXSJD_MAX_OBJ) {
        return 0;
    }
    sjd = &adxsjd_objs[i];
    buf = SJRBF_GetBufPtr(sj0);
    bsize = SJRBF_GetBufSize(sj0) / 2;
    xsize = SJRBF_GetXtrSize(sj0) / 2;
    sjd->adxb = ADXB_Create(nch, buf, bsize, bsize + xsize);
    if (sjd->adxb == 0) {
        return 0;
    }
    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    sjd->sji = sji;
    sjd->maxnch = nch;
    for (ch = 0; ch < nch; ch++) {
        sjd->sjo[ch] = sjo[ch];
    }
    sjd->stat = ADXSJD_STAT_STOP;
    adxsjd_clear(sjd);
    sjd->dtrpfunc = 0;
    sjd->dtrpobj = 0;
    sjd->dfltfunc = 0;
    sjd->dfltobj = 0;
    sjd->used = 1;
    return sjd;
}

// src: DW4 src/cri/adxsjd.c ADXSJD_Destroy
void ADXSJD_Destroy(AdxSjdObj *sjd)  {
    AdxbObj *adxb;

    if (sjd != 0) {
        adxb = sjd->adxb;
        if (adxb != 0) {
            sjd->adxb = 0;
            ADXB_Destroy(adxb);
        }
        ADXCRS_Lock();
        memset(sjd, 0, sizeof(AdxSjdObj));
        ADXCRS_Unlock();
    }
}

short *adxsjd_get_wr(void *obj, int *offset, int *room, int *until_trap);

void ADXSJD_ExecHndl(AdxSjdObj *sjd);

// src: DW4 src/cri/adxsjd.c ADXSJD_ExecServer
void ADXSJD_ExecServer(void)  {
    AdxSjdObj *sjd = adxsjd_objs;
    int i;

    for (i = ADXSJD_MAX_OBJ - 1; i >= 0; i--, sjd++) {
        if (sjd->used == 1) {
            ADXSJD_ExecHndl(sjd);
        }
    }
}
