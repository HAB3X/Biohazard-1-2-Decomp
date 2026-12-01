// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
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


// src: DW4 src/cri/sfdply.c SFD_ExecOne
int SFD_ExecOne(void *sfd) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000138);
    }
    h->pending = 1; /* Outbreak's marks a change for the server */
    sfply_ExecOne(h);
    return 0;
}

void SFD_ExecServer(void);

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

int SFPLY_DecideSvrStat(void);


// src: DW4 src/cri/sfdply.c SFD_Create
void *SFD_Create(SfdCrePrm *prm, int arg) {
    SfdPly **handles = sfply_handles;
    int slot;
    SfdPly *h;
    /* Outbreak's reports a bad parameter itself and no error when no handle is free */
    if (sfply_ChkCrePara(prm) != 0) {
        sfd_ReportError(0, 0xFF000203);
        return 0;
    }
    slot = sfply_SearchFreeHn();
    if (slot == -1) {
        return 0;
    }
    h = sfply_InitHn(prm, arg);
    handles[slot] = h;
    return h;
}

int sfply_ChkCrePara(SfdCrePrm *prm);

int sfply_SearchFreeHn(void);

SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg);

void sfply_InitMvInf(SfdMvInf *rec);

void sfply_InitPlyInf(SfdPlyInf *inf);

void sfply_InitFlowCnt(long long *cnt);

void sfply_InitTmrInf(SfdTmrInf *tmr);

void SFPLY_AddDecPic(SfdPly *h, int delta, int arg);

void SFPLY_AddSkipPic(void *sfd, int delta, int arg);

int sfply_TrCreate(SfdPly *h);

int SFD_Destroy(void *sfd);

int sfply_TrDestroy(SfdPly *h);

int SFD_Start(void *sfd);

int sfply_Start(SfdPly *h);

long sfply_TrStart(SfdPly *h);

int SFD_Stop(void *sfd);

void SFLIB_LockCs(int *cs);
void SFLIB_UnlockCs(int *cs);


// src: DW4 src/cri/sfdply.c SFPLY_Stop
int SFPLY_Stop(void *sfd) {
    SfdPly *h = sfd;
    int cs;
    int result;
    if (h->stat == 1) {
        return 0;
    }
    result = sfply_TrStop(h);
    if (result != 0) {
        return result;
    }
    /* Outbreak's resets the handle inside the library's lock and leaves the states to sfply_ResetHn */
    SFLIB_LockCs(&cs);
    SFPLY_SetResetFlg(1);
    result = sfply_ResetHn(h);
    SFPLY_SetResetFlg(0);
    SFLIB_UnlockCs(&cs);
    return result;
}

void SFPLY_SetResetFlg(int on);

int SFPLY_GetResetFlg(void);

int sfply_TrStop(SfdPly *h);

int sfply_ResetHn(SfdPly *h);

int SFD_GetWritePtr(void *sfd, SfdBufStat *inf);

int SFD_AddWritePtr(void *sfd, int a, int b);


// src: DW4 src/cri/sfdply.c SFD_TermSupply
int SFD_TermSupply(void *sfd) {
    SfdPly *h = sfd;
    int id;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000135);
    }
    id = h->trn[0].bufOut[0];
    SFBUF_SetTermFlg(h, id, 1); /* Outbreak's sets it again when it is set */
    h->pending = 1;
    return 0;
}

int SFPLY_IsTermSupply(SfdPly *h);

int SFD_GetFrm(void *sfd, int *out);

int SFD_RelFrm(void *sfd, int value);

int SFD_SetSupplySj(void *sfd, struct SfdBufInf *inf);
