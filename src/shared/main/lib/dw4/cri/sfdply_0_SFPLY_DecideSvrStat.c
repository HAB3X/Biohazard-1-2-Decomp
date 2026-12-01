// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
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


// src: DW4 src/cri/sfdply.c SFPLY_DecideSvrStat
int SFPLY_DecideSvrStat(void) {
    int count[3];
    int lock;
    SfdPly **slot;
    int i;
    int kind;
    sfd_Lock(&lock);
    count[0] = 0;
    count[1] = 0;
    count[2] = 0;
    slot = sfply_handles;
    for (i = 0; i < 8; i++) {
        SfdPly *h = *slot++;
        if (h != 0) {
            int st = h->stat;
            if (st == 0) {
                kind = 0;
            } else if (st == 6 || st < 0) {
                kind = 2;
            } else {
                kind = 1;
            }
            count[kind]++;
        }
    }
    if (count[1] != 0) {
        kind = 1;
    } else if (count[2] != 0) {
        kind = 2;
    } else {
        kind = 0;
    }
    sfply_sys_stat = kind;
    sfd_Unlock(&lock);
    return kind;
}

void *SFD_Create(SfdCrePrm *prm, int arg);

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

int SFPLY_Stop(void *sfd);

void SFPLY_SetResetFlg(int on);

int SFPLY_GetResetFlg(void);

int sfply_TrStop(SfdPly *h);

int sfply_ResetHn(SfdPly *h);

int SFD_GetWritePtr(void *sfd, SfdBufStat *inf);

int SFD_AddWritePtr(void *sfd, int a, int b);

int SFD_TermSupply(void *sfd);

int SFPLY_IsTermSupply(SfdPly *h);

int SFD_GetFrm(void *sfd, int *out);

int SFD_RelFrm(void *sfd, int value);

int SFD_SetSupplySj(void *sfd, struct SfdBufInf *inf);
