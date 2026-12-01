// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define SFD_SetAudioCh SFD_SetVideoCh
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

#define SFD_COND_VIDEO_SW 5
#define SFD_COND_AUDIO_SW 6
#define SFD_COND_EMPTY_BPIC_SKIP 7
#define SFD_COND_SYNC_MODE 15
#define SFD_COND_LIMIT_TIME 54
#define SFD_COND_TIMER_CH 61
#define SFD_COND_SYNC_EXT 71

#define MWSFD_SYNC_NONE 0
#define MWSFD_SYNC_VSYNC 1
#define MWSFD_SYNC_AUDIO 2
#define MWSFD_SYNC_EXT 3

typedef struct MwsfdPlyInf {
    int drop_frm_cnt;
    int skip_dec_cnt;
    int skip_disp_cnt;
    int skip_emptyb_cnt;
    int no_supply_cnt;
} MwsfdPlyInf;

typedef struct MwsfdFlowInf {
    long long flow[12];
} MwsfdFlowInf;
void * MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(MwsfdPly *ply) __asm__("MWSFRNA_GetOutVol");

void mwsst_SetOutVol(MwsfdSst *sst, int vol);
int mwsst_GetOutVol(MwsfdSst *sst);
int SFD_SetStmObject(void *sfd, int id, void *object, int (*cb)(void *obj, int arg), void *cbObj);

void *MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(MwsfdPly *ply);
int mwPlyGetNumSkipDec(MwsfdPly *ply);
void mwply_SetPicSkip(MwsfdPly *ply, int mode, int param);
void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf);
void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);
int mwPlyGetNumSkipEmptyB(MwsfdPly *ply);

void mwPlySetAudioSw(MwsfdPly *ply, int sw);

void mwPlySetVideoSw(MwsfdPly *ply, int sw);

void *mwPlyGetSfdHn(MwsfdPly *ply);


extern char D_00221368[];
// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn
void *mwPlyGetAdxtHn(MwsfdPly *ply) __asm__("mwSfdGetOutVol");
void *mwPlyGetAdxtHn(MwsfdPly *ply) {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00221368 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return 0;
    }
    return MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(ply);
}

int mwPlyGetNumDropFrm(MwsfdPly *ply);

int mwPlyGetNumSkipDec(MwsfdPly *ply);

void mwPlySetBpicSkip(MwsfdPly *ply, int mode);

void mwPlySetPpicSkip(MwsfdPly *ply, int mode);

void mwply_SetPicSkip(MwsfdPly *ply, int mode, int param);


extern char D_002210D8[];
extern char D_00221108[];
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh
void mwPlySetAudioCh(MwsfdPly *ply, int ch) __asm__("mwPlySetVideoCh");
void mwPlySetAudioCh(MwsfdPly *ply, int ch) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002210D8 /* "E1122616 mwPlySetAudioCh: handle is invalid." */);
        return;
    }
    if (SFD_SetAudioCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00221108 /* "E10911A mwPlySetAudioCh: Invalid ch no." */);
        return; /* matching construct: manual — the explicit return makes this call a tail jump */
    }
}

int mwPlyGetAudioCh(MwsfdPly *ply);

int mwPlyGetNumAudioCh(MwsfdPly *ply);

void mwPlySetVideoCh(MwsfdPly *ply, int ch);

int mwPlyGetVideoCh(MwsfdPly *ply);

int mwPlyGetNumVideoCh(MwsfdPly *ply);

void MWSFD_GetPlyInf(MwsfdPly *ply, SfdPlyInf *inf);

void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);

void MWSFD_SetCond(MwsfdPly *ply, int param, int value);

void MWSFD_GetCond(MwsfdPly *ply, int param, int *value);

void *MWSFD_GetStmHn(MwsfdPly *ply);

int MWSFD_GetInputSjBufSize(MwsfdPly *ply);

void MWSFD_SetFlowLimit(MwsfdPly *ply, int limit, int cap);

void MWSFD_GetFlowLimit(MwsfdPly *ply, int *limit, int *cap);

int MWSFD_SetRdSct(MwsfdPly *ply, int value);

int MWSFD_SetTrSct(MwsfdPly *ply);

void MWSFD_AdjustGetFrmTiming(MwsfdPly *ply, int value);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

struct LscObj *MWSFD_GetLscHn(MwsfdPly *ply);

void *MWSFD_GetAdxtHn__as_MWSFRNA_GetOutVol(MwsfdPly *ply);

void *MWSFD_GetSfxHn(MwsfdPly *ply);

void mwPlySetLimitTime(MwsfdPly *ply, int sec);

int mwSfdGetStat(MwsfdPly *ply);

void mwPlySetAsync(MwsfdPly *ply, int on);

void mwPlySetSyncMode(MwsfdPly *ply, int mode);

int mwPlyGetSyncMode(MwsfdPly *ply);

int mwPlyGetNumDecPool(MwsfdPly *ply);

int mwPlyGetNumTotalDec(MwsfdPly *ply);

int mwPlyGetNumIbufRoom(MwsfdPly *ply);

void mwSfdGetTime(MwsfdPly *ply, int *count, int *unit);

void mwPlySetFastHalfpel(MwsfdPly *ply, int value);

void mwPlySetAdjustY16(MwsfdPly *ply, int value);

void mwSfdSetOutVol(MwsfdPly *ply, int vol);

int mwSfdGetOutVol(MwsfdPly *ply);

void mwSfdSetOutPan(MwsfdPly *ply, int channel, int pan);

int mwSfdGetOutPan(MwsfdPly *ply, int channel);

void mwPlySetIpicOnly(MwsfdPly *ply, int on);

void mwPlySetNeverSkip(MwsfdPly *ply, int on);

void mwPlyEntryDecExecCb(MwsfdPly *ply, int value);

void mwPlyEntryDecSkipCb(MwsfdPly *ply, int value);

int mwPlyGetNumSkipEmptyB(MwsfdPly *ply);

void mwPlySetEmptyBpicSkip(MwsfdPly *ply, int mode);

SfdSj *mwPlyGetInputSj(MwsfdPly *ply);

void mwPlyGetPlyInf(MwsfdPly *ply, MwsfdPlyInf *out);

void mwPlyGetFlowInf(MwsfdPly *ply, MwsfdFlowInf *out);

void mwPlySetReloadTime(MwsfdPly *ply, float ratio);

int mwPlyGetFsizeByte(MwsfdPly *ply);

int mwply_GetStmStatRead(MwsfdPly *ply);

void mwPlySetSpeed(MwsfdPly *ply, int speed);

void mwPlySetFloatSpeed(MwsfdPly *ply, float speed);

void mwply_SetVideoAutoOff(MwsfdPly *ply, int value);

void mwply_SetAudioAutoOff(MwsfdPly *ply, int value);

void mwply_SetCond73(MwsfdPly *ply, int value);

void mwply_SetSystemEndcodeSkip(MwsfdPly *ply, int value);

void mwply_SetVideoEndcodeSkip(MwsfdPly *ply, int value);

void mwply_SetSeqHdrData(MwsfdPly *ply, int a, int b);

void mwply_SetSeqHdrCbFn(MwsfdPly *ply, int a, int b);

void mwply_SetPesCbFn(MwsfdPly *ply, int a, int b);

void mwply_SetCond95(MwsfdPly *ply, int a, int b);

int mwply_SetStmObject(MwsfdPly *ply, int id, void *object, int (*cb)(void *obj, int arg), void *cbObj);

void mwPlySetTimerCh(int ch);

int mwPlyGetTimerCh(void);
