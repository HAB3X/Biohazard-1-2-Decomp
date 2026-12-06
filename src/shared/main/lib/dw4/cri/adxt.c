// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#ifdef VERSION_F2   /* File 2's names for these */
#define E02080810_ADXT_StartMemIdx_parameter_error D_0021D2E0
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define E8101207_can_t_create_sj_ADXT_StartMemIdx D_0021D310
#endif
#include "dw4/cri/adxsjd_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_adxt.h"
#include "dw4/string.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxamp.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/ps2rna.h"

extern char E02080805_ADXT_Destroy_parameter_error[];

extern char E02080840_ADXT_SetSvrFreq_parameter_error[];

extern char E02080811_ADXT_StartAfs_parameter_error[];

extern char E8101202_ADXT_StartAfs_can_t_open[];

extern char E02080809_ADXT_StartMem2_parameter_error[];
extern char E02080807_ADXT_StartFname_parameter_error[];
extern char E02080810_ADXT_StartMemIdx_parameter_error[];
extern char E8101207_can_t_create_sj_ADXT_StartMemIdx[];
extern char E02080860_ADXT_SetKeyString_parameter_error[];

extern char E8101207_can_t_create_sj_ADXT_StartMem[];

void adxt_detach_ac3(AdxtObj *adxt);

void ADXT_DetachPl2(AdxtObj *adxt);

// src: DW4 src/cri/adxt.c ADXT_Destroy
void ADXT_Destroy(AdxtObj *adxt)  {
    AdxStmObj *stm;
    int i;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080805_ADXT_Destroy_parameter_error);
        return;
    }
    adxt_detach_ac3(adxt); /* Outbreak's detaches no AHX */
    ADXT_DetachPl2(adxt);
    if (adxt->used == 1) {
        ADXT_Stop(adxt);
    }
    if (adxt->rna != 0) {
        Ps2Rna *rna = adxt->rna;
        adxt->rna = 0;
        ADXRNA_Destroy(rna);
    }
    if (adxt->sjd != 0) {
        AdxSjdObj *sjd = adxt->sjd;
        adxt->sjd = 0;
        ADXSJD_Destroy(sjd);
    }
    if ((stm = adxt->stm) != 0) {
        adxt->stm = 0;
        ADXSTM_EntryEosFunc(stm, 0, 0);
        ADXSTM_Destroy(stm);
    }
    if (adxt->lsc != 0) {
        LscObj *lsc = adxt->lsc;
        adxt->lsc = 0;
        LSC_Destroy(lsc);
    }
    ADXCRS_Lock();
    if (adxt->sjf != 0) {
        SfdSj *sj = adxt->sjf;
        adxt->sjf = 0;
        sj->vtbl->destroy(sj);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        if (adxt->sjo[i] != 0) {
            SfdSj *sj = adxt->sjo[i];
            adxt->sjo[i] = 0;
            sj->vtbl->destroy(sj);
        }
        if (adxt->ampsji[i] != 0) {
            SfdSj *sj = adxt->ampsji[i];
            adxt->ampsji[i] = 0;
            sj->vtbl->destroy(sj);
        }
        if (adxt->ampsjo[i] != 0) {
            SfdSj *sj = adxt->ampsjo[i];
            adxt->ampsjo[i] = 0;
            sj->vtbl->destroy(sj);
        }
    }
    if (adxt->amp != 0) {
        AdxAmpObj *amp = adxt->amp;
        adxt->amp = 0;
        ADXAMP_Destroy(amp);
    }
    memset(adxt, 0, sizeof(AdxtObj));
    adxt->used = 0;
    ADXCRS_Unlock();
}

void adxt_start_sj(AdxtObj *adxt, SfdSj *sji);

void ADXT_Stop(AdxtObj *adxt);

// src: DW4 src/cri/adxt.c ADXT_SetSvrFreq
void ADXT_SetSvrFreq(AdxtObj *adxt, int freq)  {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080840_ADXT_SetSvrFreq_parameter_error);
        return;
    }
    adxt->svrfreq = freq; /* Outbreak's keeps no library-wide frequency */
}

void ADXT_SetOutputMono(int flag) {
    ADX_SetDecodeSteAsMonoSw(flag);
}

void ADXT_SetKeyString(AdxtObj *adxt, char *str) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080860_ADXT_SetKeyString_parameter_error);
        return;
    }
    ADXSJD_SetExtString(adxt->sjd, str);
}

/* Plays file `flid` of AFS partition `ptid`; the stream itself starts once the handle has stopped. */
// src: DW4 src/cri/adxt.c ADXT_StartAfs
void ADXT_StartAfs(AdxtObj *adxt, int ptid, int flid)  {
    char idstr[16];
    void *dir;
    int ofst;
    int nsct;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080811_ADXT_StartAfs_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    if (ADXF_GetFnameRangeEx(ptid, flid, adxt->fnbuf, &dir, &ofst, &nsct) != 0) {
        return;
    }
    if (adxt->stm == 0) {
        ADXERR_ItoA2(ptid, flid, idstr, 16);
        ADXERR_CallErrFunc2(E8101202_ADXT_StartAfs_can_t_open, idstr);
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
    } else {
        adxt->fname = adxt->fnbuf;
        adxt->dir = dir;
        adxt->ofst = ofst;
        adxt->nsct = nsct;
        adxt->stat = ADXT_STAT_DECINFO;
        adxt->stm_req = 1;
        adxt->pmode = ADXT_PMODE_AFS;
        adxt->lnkflg = 0; /* Outbreak's clears the switch itself */
    }
}

/* Stops the handle and queues file `fname`; the stream itself starts once the handle has stopped. */
void ADXT_StartFname(AdxtObj *adxt, char *fname) {
    if (adxt == 0 || fname == 0) {
        ADXERR_CallErrFunc1(E02080807_ADXT_StartFname_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    strcpy(adxt->fnbuf, fname);
    adxt->fname = adxt->fnbuf;
    adxt->dir = 0;
    adxt->ofst = 0;
    adxt->nsct = 0xFFFFF;
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->stm_req = 1;
    adxt->pmode = ADXT_PMODE_FNAME;
    adxt->lnkflg = 0;
}

void ADXT_StartMem(AdxtObj *adxt, char *data) {
    ADXT_StartMem2(adxt, data, 0x40000000);
}

// src: DW4 src/cri/adxt.c ADXT_StartMem2
void ADXT_StartMem2(AdxtObj *adxt, char *data, int size)  {
    SfdSj *sj;

    if (adxt == 0 || data == 0 || size < 0) {
        ADXERR_CallErrFunc1(E02080809_ADXT_StartMem2_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    sj = SJMEM_Create(data, size);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMem);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0; /* Outbreak's clears the switch itself */
    ADXCRS_Unlock();
}
/* a big-endian word of an ACX file */
#define ACX_WORD(x) \
    ((int)((((unsigned int)(x) >> 24) | ((x) << 24)) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00))))

/* Plays stream `no` of an ACX file in memory. */
void ADXT_StartMemIdx(AdxtObj *adxt, AcxHeader *acx, int no) {
    SfdSj *sj;

    if (adxt == 0 || acx == 0 || no < 0) {
        ADXERR_CallErrFunc1(E02080810_ADXT_StartMemIdx_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    if (no >= ACX_WORD(acx->count) || no < 0) {
        return;
    }
    ADXCRS_Lock();
    sj = SJMEM_Create((char *)acx + ACX_WORD((no + acx->ent)->ofst), 0x40000000);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMemIdx);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0;
    ADXCRS_Unlock();
}

