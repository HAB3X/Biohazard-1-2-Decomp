// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

typedef void (*SfdCntFn)(SfdPly *h, int arg, int *counter);
typedef void (*SfdTmrFn)(SfdPly *h, int arg, SfdPlyInf *tmr);

extern int SFPLY_cond_dfl_guard[];
extern void (*sfply_vbin_nest)(SfdPly *h, int value);
extern SfdPly *sfply_handles[8];
extern int sfply_sys_stat;
extern unsigned int sfply_last_hnctrl_wksiz;

extern int sfply_reset_flg;
extern void (*SFPLY_ResetPtsm)(SfdPtsm *ptsm);

long SFPL2_Pause(SfdPly *h, unsigned int mode);
long sfpl2_PauseExec(SfdPly *h, int mode);
long sfpl2_TrPause(SfdPly *h, int value);
void sfply_ChkCondDfl(void);
void sfply_ExecOne(SfdPly *h);
void sfply_ExecOneSub(SfdPly *h);
int sfply_TrExecServer(SfdPly *h);
int sfply_StatStop(SfdPly *h);
int sfply_StatPrep(SfdPly *h);
int sfply_IsPrepEnd(SfdPly *h);
void sfply_AdjustPrepEnd(SfdPly *h);
void sfply_FixAvPlay(SfdPly *h);
void sfply_AdjustSyncMode(SfdPly *h);
void sfply_AdjustEtrg(SfdPly *h);
int sfply_StatStby(SfdPly *h);
int sfply_StatPlay(SfdPly *h);
int sfply_StatFin(SfdPly *h);
int sfply_IsStartSync(SfdPly *h);
long sfply_ChkBpa(SfdPly *h);
int sfply_IsBpaOn(SfdPly *h);
int sfply_IsBpaOff(SfdPly *h);
int sfply_IsAnyoneTerm(SfdPly *h);
int sfply_EnoughViData(SfdPly *h);
int sfply_EnoughAiData(SfdPly *h);
int sfply_ChkFin(SfdPly *h);
int sfply_IsEtime(SfdPly *h);
int sfply_IsEtrg(SfdPly *h);
int sfply_IsStagnant(SfdPly *h);
int sfply_IsPlayTimeAutoStop(SfdPly *h);
int sfply_Fin(SfdPly *h);
int sfply_ChkCrePara(SfdCrePrm *prm);
int sfply_SearchFreeHn(void);
SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg);
void sfply_InitMvInf(SfdMvInf *rec);
void sfply_InitPlyInf(SfdPlyInf *tmr);
void sfply_InitFlowCnt(long long *cnt);
void sfply_InitTmrInf(SfdTmrInf *tmr);
int sfply_TrCreate(SfdPly *h);
int sfply_TrDestroy(SfdPly *h);
int sfply_Start(SfdPly *h);
long sfply_TrStart(SfdPly *h);
void SFPLY_SetResetFlg(int on);
int sfply_TrStop(SfdPly *h);
int sfply_ResetHn(SfdPly *h);

int SFD_GetPaStat(void *sfd);

int SFD_Pause(void *sfd, int sw);

long SFPL2_Pause(SfdPly *h, unsigned int mode);

long sfpl2_PauseExec(SfdPly *h, int mode);

long sfpl2_TrPause(SfdPly *h, int value);

int SFD_Standby(void *sfd);

int SFPL2_Standby(void *sfd);

int SFD_SetSpeed(void *sfd, int value);

int SFD_SetAudioCh(void *sfd, int value);

int SFD_SetVideoCh(void *sfd, int value);

void sfmpvps2_Init(void);

void sfply_ChkCondDfl(void);

void SFD_VsyncSvr(void);

void SFD_VbOut(void);

int SFD_IsHnSvrWait(void *sfd);

int SFD_IsSvrDone(void);

int SFD_ExecOne(void *sfd);

void SFD_ExecServer(void);

void sfply_ExecOne(SfdPly *h);

void sfply_ExecOneSub(SfdPly *h);

int sfply_TrExecServer(SfdPly *h);

int sfply_StatStop(SfdPly *h);

int sfply_StatPrep(SfdPly *h);

int sfply_IsPrepEnd(SfdPly *h);

void sfply_AdjustPrepEnd(SfdPly *h);


// src: DW4 src/cri/sfdply.c sfply_FixAvPlay
void sfply_FixAvPlay(SfdPly *h) {
    int *c = h->cond;
    if (c[SFD_COND_VIDEO] == 1 && SFBUF_GetWTot(h, 1) == 0 && SFBUF_GetRTot(h, 1) == 0) {
        c[SFD_COND_VIDEO] = 0;
    }
    if (c[SFD_COND_AUDIO] == 1 && SFBUF_GetWTot(h, 2) == 0 && SFBUF_GetRTot(h, 2) == 0) {
        c[SFD_COND_AUDIO] = 0;
    }
    SFSEE_FixAvPlay(h, c[SFD_COND_VIDEO], c[SFD_COND_AUDIO]);
}


// src: DW4 src/cri/sfdply.c sfply_AdjustSyncMode
void sfply_AdjustSyncMode(SfdPly *h) {
    int *c = h->cond;
    if (c[SFD_COND_AUDIO] == 0 && c[SFD_COND_SYNCMODE] == 2) {
        SFSET_SetCond(h, SFD_COND_SYNCMODE, 1);
    }
    if (c[SFD_COND_VIDEO] == 0 && c[SFD_COND_SYNCMODE] == 1) {
        SFSET_SetCond(h, SFD_COND_SYNCMODE, 2);
    }
}

void sfply_AdjustEtrg(SfdPly *h);

int sfply_StatStby(SfdPly *h);

int sfply_StatPlay(SfdPly *h);

int sfply_StatFin(SfdPly *h);

int sfply_IsStartSync(SfdPly *h);

long sfply_ChkBpa(SfdPly *h);


// src: DW4 src/cri/sfdply.c sfply_IsBpaOn
int sfply_IsBpaOn(SfdPly *h) {
    SfdPlyInf *t = &h->plyInf;
    int v[2];
    SfdTim *d;
    int a, b;
    if (SFSET_GetCond(h, 67) == 0) return 0;
    if (SFSET_GetCond(h, 15) == 0) return 0;
    if (h->pause != 0) return 0;
    if (h->stat != 4) return 0;
    if (sfply_IsAnyoneTerm(h) != 0) return 0;
    if (SFSET_GetCond(h, 5) == 1 && t->vidShort == 0) return 0;
    if (SFSET_GetCond(h, 6) == 1 && SFBUF_RingGetDataSiz(h, 2) > 0) return 0;
    if (SFTRN_IsSetup(h, 1) != 0 && SFBUF_RingGetDataSiz(h, 0) > 0) return 0;
    if (SFSET_GetCond(h, 5) == 1 && sfply_EnoughViData(h) != 0) return 0;
    SFTIM_GetTime(h, &v[0], &v[1]);
    d = &h->tim;
    a = d->dec_unit;
    b = d->dec_time;
    b -= UTY_MulDiv(SFSET_GetCond(h, 68), a, 1000000);
    if (v[0] <= 0 || b <= 0) return 0;
    return SFD_CmpTime(v[0], v[1], b, a) == 0;
}


// src: DW4 src/cri/sfdply.c sfply_IsBpaOff
int sfply_IsBpaOff(SfdPly *h) {
    int v[2];
    SfdTim *d;
    int a, b;
    if (sfply_IsAnyoneTerm(h) != 0) return 1;
    if (SFSET_GetCond(h, 5) == 1 && sfply_EnoughViData(h) != 0) return 1;
    if (SFSET_GetCond(h, 6) == 1 && sfply_EnoughAiData(h) != 0) return 1;
    SFTIM_GetTime(h, &v[0], &v[1]);
    d = &h->tim;
    a = d->dec_unit;
    b = d->dec_time;
    return SFD_CmpTime(v[0], v[1], b - UTY_MulDiv(SFSET_GetCond(h, 69), a, 1000000), a) != 0;
}

int sfply_IsAnyoneTerm(SfdPly *h);


// src: DW4 src/cri/sfdply.c sfply_EnoughViData
int sfply_EnoughViData(SfdPly *h) {
    SfdBufInf *e = &h->buf[h->trn[2].bufIn].u.ring.sup;
    SfdSj *sj = e->sj;
    int v = sj->vtbl->getNumData(sj, 1);
    if (v < e->size * 80 / 100 && v < SFSET_GetCond(h, 70)) {
        return 0;
    }
    return 1;
}


// src: DW4 src/cri/sfdply.c sfply_EnoughAiData
int sfply_EnoughAiData(SfdPly *h) {
    SfdBufInf *e = &h->buf[h->trn[3].bufIn].u.ring.sup;
    SfdSj *sj = e->sj;
    if (sj->vtbl->getNumData(sj, 1) < e->size * 80 / 100) {
        return 0;
    }
    return 1;
}

int sfply_ChkFin(SfdPly *h);


// src: DW4 src/cri/sfdply.c sfply_IsEtime
int sfply_IsEtime(SfdPly *h) {
    int *c = h->cond;
    int first;
    int second;
    int request;
    int value;
    request = c[SFD_COND_ETIME];
    value = c[SFD_COND_ETUNIT];
    if (request == -4) {
        return 0;
    }
    SFTIM_GetTime(h, &first, &second);
    if (first < 0) {
        return 0;
    }
    return UTY_CmpTime(first, second, request, value) == 0;
}


// src: DW4 src/cri/sfdply.c sfply_IsEtrg
int sfply_IsEtrg(SfdPly *h) {
    int *c = h->cond;
    int check6;
    int check7;
    unsigned int mode;
    int result;
    if (c[SFD_COND_AUDIO] == 0 && c[SFD_COND_VIDEO] == 0) {
        return 1;
    }
    check6 = SFTRN_GetTermFlg(h, 6);
    check7 = SFTRN_GetTermFlg(h, 7);
    mode = SFSET_GetCond(h, 25);
    result = 0;
    switch (mode) {
    case 0:
        result = check7 & check6;
        break;
    case 1:
        result = check7;
        break;
    case 2:
        result = check6;
        break;
    case 3:
        result = check7 | check6;
        break;
    }
    return result;
}


// src: DW4 src/cri/sfdply.c sfply_IsStagnant
int sfply_IsStagnant(SfdPly *h) {
    SfdPlyInf *t = &h->plyInf;
    if (h->stat != 4 || h->pause == 1 || t->bpaActive == 1) return 0;
    return SFTIM_IsStagnant(h) != 0;
}


// src: DW4 src/cri/sfdply.c sfply_IsPlayTimeAutoStop
int sfply_IsPlayTimeAutoStop(SfdPly *h) {
    SfdPlyInf *t = &h->plyInf;
    int v[2];
    if (h->stat != 4 || h->pause == 1 || t->bpaActive == 1) return 0;
    if (SFTIM_GetTimeSub(h, &v[0], &v[1]) != 0) return 0;
    if (v[0] < 0) return 0;
    return SFD_CmpTime(SFSET_GetCond(h, 54), 1000, v[0], v[1]) != 0;
}

int sfply_Fin(SfdPly *h);

int SFPLY_DecideSvrStat(void);

void *SFD_Create(SfdCrePrm *prm, int arg);

int sfply_ChkCrePara(SfdCrePrm *prm);

int sfply_SearchFreeHn(void);

SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg);

void sfply_InitMvInf(SfdMvInf *rec);

void sfply_InitPlyInf(SfdPlyInf *inf);

void sfply_InitFlowCnt(long long *cnt);

void sfply_InitTmrInf(SfdTmrInf *tmr);


// src: DW4 src/cri/sfdply.c SFPLY_AddDecPic
void SFPLY_AddDecPic(SfdPly *h, int delta, int arg) {
    int *counter = &h->plyInf.numTotalDec;
    SfdCntFn fn;
    *counter += delta;
    fn = (SfdCntFn)SFSET_GetCond(h, 36);
    if (fn != 0) {
        fn(h, arg, counter);
    }
}


// src: DW4 src/cri/sfdply.c SFPLY_AddSkipPic
void SFPLY_AddSkipPic(void *sfd, int delta, int arg) {
    SfdPly *h = sfd;
    SfdPlyInf *t = &h->plyInf;
    SfdTmrFn fn;
    t->numSkip += delta;
    fn = (SfdTmrFn)SFSET_GetCond(h, 37);
    if (fn != 0) {
        fn(h, arg, t);
    }
}

int sfply_TrCreate(SfdPly *h);

int SFD_Destroy(void *sfd);

int sfply_TrDestroy(SfdPly *h);

int SFD_Start(void *sfd);

int sfply_Start(SfdPly *h);

long sfply_TrStart(SfdPly *h);

int SFD_Stop(void *sfd);

int SFPLY_Stop(void *sfd);

void SFPLY_SetResetFlg(int on);

int SFPLY_GetResetFlg(void);

int sfply_TrStop(SfdPly *h);

int sfply_ResetHn(SfdPly *h);

int SFD_GetWritePtr(void *sfd, SfdBufStat *inf);

int SFD_AddWritePtr(void *sfd, int a, int b);

int SFD_TermSupply(void *sfd);


// src: DW4 src/cri/sfdply.c SFPLY_IsTermSupply
int SFPLY_IsTermSupply(SfdPly *h) {
    return SFBUF_GetTermFlg(h, h->trn[0].bufOut[0]) != 0;
}

int SFD_GetFrm(void *sfd, int *out);


// src: DW4 src/cri/sfdply.c SFD_RelFrm
int SFD_RelFrm(void *sfd, int value) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000137);
    }
    h->plyInf.frmOut = 0;
    return SFTRN_CallTrtTrif(h, 6, 12, value, 0);
}

int SFD_SetSupplySj(void *sfd, struct SfdBufInf *inf);
