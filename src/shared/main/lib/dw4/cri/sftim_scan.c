// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/support/softfloat.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

typedef void (*SfdTcFn)(int rate, SfdTimeCode *tc, int *time, int *unit);

extern SfdTcFn sftim_tc2time[][2];
extern long sftim_as_pts;
extern int sftim_a_sample;
extern int sftim_v_time;
extern int sftim_v_sample;

void SFTIM_InitTcode(SfdTimeCode *tc);
void sftim_HnVbIn(SfdPly *hn);
void sftim_CntupHnVbIn(SfdPly *hn);
int sftim_IsTimeIncre(SfdPly *hn);
int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim);
void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);
void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate);
int sftim_IsAudioStagnant(SfdPly *hn);
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);
int sftim_GetTimeNone(void *sfd, int *time, int *unit);
int sftim_GetTimeVsync(void *sfd, int *time, int *unit);
int sftim_GetTimeExtClock(void *sfd, int *time, int *unit);
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);
int sftim_UpdateTimeHn(SfdPly *hn);
void sftim_UpdateTime(SfdPly *hn);
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);
void sftim_AddExtClock(SfdPly *hn, int pos, int rate);
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay);
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);
void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

#define EMPTY_MACRO() do { } while (0)
void SFTIM_Init(SfdTimLib *lib, int vrate);

void SFTIM_Finish(SfdTimLib *lib);

void SFTIM_InitHn(void *sfd, SfdTim *tim);

void SFTIM_InitTtu(SfdTimeRec *rec, int time);

void SFTIM_InitTcode(SfdTimeCode *tc);

void SFTIM_UpdateItime(SfdTim *tim, int now);

int SFTIM_GetNextItime(SfdTim *tim, int now);

void SFTIM_VbIn(void);

void sftim_HnVbIn(SfdPly *hn);

void sftim_CntupHnVbIn(SfdPly *hn);

int sftim_IsTimeIncre(SfdPly *hn);


// src: DW4 src/cri/sftim.c sftim_IsVbinStIncre
int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim) {
    if (*(volatile int *)&tim->count == -1) {
        return 0;
    }
    return hn->reqStat == 4;
}

void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);

void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate);

int SFTIM_IsStagnant(void *sfd);


// src: DW4 src/cri/sftim.c sftim_IsAudioStagnant
int sftim_IsAudioStagnant(SfdPly *hn) {
    int pos;
    int rate;
    int threshold;
    if (SFSET_GetCond(hn, 6) == 0) {
        return 0;
    }
    threshold = SFSET_GetCond(hn, 51);
    if (threshold == 0) {
        return threshold;
    }
    sftim_GetVtimeTmr(hn, &hn->tim, &pos, &rate);
    return threshold < pos / rate;
}

int SFTIM_GetAudioStartSample(void *timp, int scale);

int SFTIM_GetVideoStartSample(SfdTim *tim, int scale, int *valid);

void SFTIM_SetStartTime(SfdTim *tim, int a, int b);

int SFD_GetTime(void *sfd, int *time, int *unit);

int SFTIM_GetTimeSub(void *sfd, int *time, int *unit);

int SFD_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int SFTIM_GetTime(void *sfd, int *time, int *unit);

int SFD_GetNowTime(SfdPly *hn, int *time, int *unit);


// src: DW4 src/cri/sftim.c SFTIM_GetNowTime
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit) {
    char guard[16];
    SfdTimeFn *table;
    SfdTimeFn fn;
    int ret;
    sfd_Lock(guard);
    table = hn->tim.timefn;
    table += SFSET_GetCond(hn, 15);
    fn = *table;
    if (fn == 0) {
        fn = sftim_GetTimeNone;
    }
    ret = fn(hn, time, unit);
    sfd_Unlock(guard);
    return ret;
}

int sftim_GetTimeNone(void *sfd, int *time, int *unit);


// src: DW4 src/cri/sftim.c sftim_GetTimeVsync
int sftim_GetTimeVsync(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    int r = SFTIM_ChkRegularTime(hn, time, unit);
    SfdTim *tim = &hn->tim;
    if (r == 0) {
        return r;
    }
    *time = tim->stream_pos;
    *unit = sfd_lib.tim.vrate;
    return 0;
}

int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);

int sftim_GetTimeExtClock(void *sfd, int *time, int *unit);

int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit);

int SFD_OutUsrFrmSync(SfdPly *hn);


// src: DW4 src/cri/sftim.c SFD_SetUsrIsSkipFn
int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn) {
    SfdPly *hn = sfd;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000124);
    }
    hn->tim.isSkipFn = fn;
    return 0;
}

int SFD_CmpTime(int num0, int den0, int num1, int den1);

int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn);

int SFD_SetExtClockFn(void *sfd, int (*get)(int ctx, int *time, int *unit), int wrap, int ctx);

int SFD_UpdateTime(void *sfd);

int sftim_UpdateTimeHn(SfdPly *hn);

void sftim_UpdateTime(SfdPly *hn);

void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index);

void SFTIM_Tc2Time(SfdTimeCode *tc, int *time, int *unit);

void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time23D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time29D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time59D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void SFTIM_Pause(void *sfd, unsigned int kind);

void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);

void sftim_AddExtClock(SfdPly *hn, int pos, int rate);

void SFTIM_GetTimeOneFrmVideo(void *sfd, int *scale, int *rate);

int SFD_GetFps(void *sfd, int *rate);


// src: DW4 src/cri/sftim.c SFD_GetPlayFps
int SFD_GetPlayFps(SfdPly *hn, int *out) {
    SfdTim *tim;
    int type;
    *out = -1;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000118);
    }
    type = hn->mvInf.frameRate;
    tim = &hn->tim;
    if (type == 0) {
        return 0;
    }
    *out = UTY_MulDiv(SFTIM_prate[type], tim->speed, 1000);
    return 0;
}

int SFTIM_IsGetFrmTime(void *sfd, SfdFrameInfo *frm);


// src: DW4 src/cri/sftim.c SFTIM_IsGetFrmTimeTunit
int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit) {
    SfdPly *hn = sfd;
    int *cond = hn->cond;
    int verdict;
    if (cond[14] != 0) {
        return 1;
    }
    SFTIM_IsExecTime(hn, time, unit, &verdict, cond[44]);
    return verdict;
}

int SFD_OutDispSync(SfdPly *hn, int a, int b);


// src: DW4 src/cri/sftim.c SFD_IsDrawTime
int SFD_IsDrawTime(SfdPly *hn, int time, int unit, int *verdict) {
    int refused;
    int *cond;
    *verdict = 0;
    refused = SFLIB_CheckHn(hn);
    cond = hn->cond;
    if (refused != 0) {
        return sfd_ReportError(0, 0xFF000126);
    }
    if (cond[14] == 0) {
        *verdict = 1;
        return 0;
    }
    if (hn->reqStat != 4) {
        *verdict = 0;
        return 0;
    }
    SFTIM_IsExecTime(hn, time, unit, verdict, cond[45]);
    return 0;
}


// src: DW4 src/cri/sftim.c SFTIM_IsExecTime
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay) {
    SfdTimLib *lib = &sfd_lib.tim;
    int t, u;
    float vt;
    float at;
    SFTIM_GetTime(hn, &t, &u);
    if (u == 1) {
        if (t == -2) {
            *decision = 1;
            return;
        }
        sftim_IsTakeOffExecTime(hn, time, unit, decision);
        return;
    }
    t += u * delay / lib->vrate;
    vt = (float)time * 10000.0f / (float)unit;
    at = (float)t * 10000.0f / (float)u;
    if (hn->cond[SFD_COND_SYNCMODE] != 1) {
        sftim_IsGrExecTime(hn, decision, vt, at);
        return;
    }
    if (vt <= at)
        *decision = 1;
    else
        *decision = 0;
}

void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);

void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

int SFTIM_IsVideoTerm(void *sfd);

void SFTIM_SetSpeed(void *sfd, int value);

int SFTIM_GetSpeed(void *sfd);

void SFTMR_InitTsum(SfdTsum *tsum);

void SFTMR_AddTsum(SfdTsum *tsum, long time);
