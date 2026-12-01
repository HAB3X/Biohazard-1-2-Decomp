// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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
int sftim_UpdateTimeHn(SfdPly *hn) __asm__("SFD_UpdateTime");
int sftim_UpdateTimeHn(SfdPly *hn);
void sftim_UpdateTime(SfdPly *hn);
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);
void sftim_AddExtClock(SfdPly *hn, int pos, int rate);
void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay);
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);
void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

#define EMPTY_MACRO() do { } while (0)

// src: DW4 src/cri/sftim.c SFTIM_Init
void SFTIM_Init(SfdTimLib *lib, int vrate) {
    EMPTY_MACRO();
    lib->vcount = 0;
    lib->rsv = 0;
    lib->vrate = vrate;
}


// src: DW4 src/cri/sftim.c SFTIM_Finish
void SFTIM_Finish(SfdTimLib *lib) {
}

void SFTIM_InitHn(void *sfd, SfdTim *tim);

void SFTIM_InitTtu(SfdTimeRec *rec, int time);

void SFTIM_InitTcode(SfdTimeCode *tc);

void SFTIM_UpdateItime(SfdTim *tim, int now);

int SFTIM_GetNextItime(SfdTim *tim, int now);

void SFTIM_VbIn(void);

void sftim_HnVbIn(SfdPly *hn);

void sftim_CntupHnVbIn(SfdPly *hn);

int sftim_IsTimeIncre(SfdPly *hn);

int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim);

void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);

void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate);


// src: DW4 src/cri/sftim.c SFTIM_IsStagnant
int SFTIM_IsStagnant(void *sfd) {
    SfdPly *hn = sfd;
    if (sftim_IsAudioStagnant(hn) != 0) {
        sfd_ReportError(hn, 0xFF000222);
        return 1;
    }
    return 0;
}

int sftim_IsAudioStagnant(SfdPly *hn);

int SFTIM_GetAudioStartSample(void *timp, int scale);

int SFTIM_GetVideoStartSample(SfdTim *tim, int scale, int *valid);

void SFTIM_SetStartTime(SfdTim *tim, int a, int b);


// src: DW4 src/cri/sftim.c SFD_GetTime
int SFD_GetTime(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000121);
    }
    return SFTIM_GetTimeSub(hn, time, unit);
}

int SFTIM_GetTimeSub(void *sfd, int *time, int *unit);


// src: DW4 src/cri/sftim.c SFD_GetTimeAfterSeek
int SFD_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit) {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000127);
    }
    return sfdtim_GetTimeAfterSeek(hn, time, unit);
}


// src: DW4 src/cri/sftim.c sfdtim_GetTimeAfterSeek
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit) {
    SFTIM_GetTime(hn, time, unit);
}

int SFTIM_GetTime(void *sfd, int *time, int *unit);


// src: DW4 src/cri/sftim.c SFD_GetNowTime
int SFD_GetNowTime(SfdPly *hn, int *time, int *unit) {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000128);
    }
    return SFTIM_GetNowTime(hn, time, unit);
}

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);


// src: DW4 src/cri/sftim.c sftim_GetTimeNone
int sftim_GetTimeNone(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;

    if (SFTIM_ChkRegularTime(hn, time, unit) == 0) {
        return 0;
    }
    *time = -2;
    *unit = 1;
    return 0;
}

int sftim_GetTimeVsync(void *sfd, int *time, int *unit);


// src: DW4 src/cri/sftim.c sftim_GetTimeUfrm
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit) {
    SFTIM_ChkRegularTime(sfd, time, unit);
    return 0;
}

int sftim_GetTimeExtClock(void *sfd, int *time, int *unit);


// src: DW4 src/cri/sftim.c SFTIM_ChkRegularTime
int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    int state = hn->stat;
    if ((state != 4) && (state != -4) && (state != 6) && (state != -6)) {
        *time = -1;
        *unit = 1;
        return 0;
    }
    return 1;
}

int SFD_OutUsrFrmSync(SfdPly *hn);

int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn);


// src: DW4 src/cri/sftim.c SFD_CmpTime
int SFD_CmpTime(int num0, int den0, int num1, int den1) {
    return UTY_CmpTime(num0, den0, num1, den1);
}

int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn);

int SFD_SetExtClockFn(void *sfd, int (*get)(int ctx, int *time, int *unit), int wrap, int ctx);

int SFD_UpdateTime(void *sfd);


// src: DW4 src/cri/sftim.c sftim_UpdateTimeHn
int sftim_UpdateTimeHn(SfdPly *hn) {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00012A);
    }
    if (SFSET_GetCond(hn, 71) == 1) {
        return 0;
    }
    sftim_UpdateTime(hn);
    return 0;
}

void sftim_UpdateTime(SfdPly *hn);

void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index);


// src: DW4 src/cri/sftim.c SFTIM_Tc2Time
void SFTIM_Tc2Time(SfdTimeCode *tc, int *time, int *unit) {
    int type = tc->rate;
    int context = SFTIM_prate[type];
    SfdTcFn handler = sftim_tc2time[type][tc->drop];
    if (handler == 0) {
        sfd_ReportError(0, 0xFF000221);
        *time = 0;
        *unit = 1;
        return;
    }
    handler(context, tc, time, unit);
}

void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);


// src: DW4 src/cri/sftim.c sftim_Tc2Time23N
void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(24000, tc, ticks, out_rate);
    *out_rate = rate;
}


// src: DW4 src/cri/sftim.c sftim_Tc2Time29N
void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(30000, tc, ticks, out_rate);
    *out_rate = rate;
}


// src: DW4 src/cri/sftim.c sftim_Tc2Time59N
void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(60000, tc, ticks, out_rate);
    *out_rate = rate;
}

void sftim_Tc2Time23D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time29D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_Tc2Time59D(int rate, SfdTimeCode *tc, int *ticks, int *out_rate);


// src: DW4 src/cri/sftim.c SFTIM_Pause
void SFTIM_Pause(void *sfd, unsigned int kind) {
    SfdPly *hn = sfd;
    int pos;
    int rate;
    switch (kind) {
    case 0:
    case 1:
        break;
    case 2:
        SFTIM_GetTimeOneFrmVideo(hn, &pos, &rate);
        sftim_AddHnVbIn(hn, pos, rate);
        sftim_AddExtClock(hn, pos, rate);
        break;
    }
}

void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);

void sftim_AddExtClock(SfdPly *hn, int pos, int rate);


// src: DW4 src/cri/sftim.c SFTIM_GetTimeOneFrmVideo
void SFTIM_GetTimeOneFrmVideo(void *sfd, int *scale, int *rate) {
    SfdPly *hn = sfd;
    int index = hn->mvInf.frameRate;
    int value;
    if (index == 0) {
        *scale = 0;
        *rate = 29970;
        return;
    }
    value = SFTIM_prate[index];
    *scale = 1000;
    *rate = value;
}


// src: DW4 src/cri/sftim.c SFD_GetFps
int SFD_GetFps(void *sfd, int *rate) {
    SfdPly *hn = sfd;
    int index;
    *rate = -1;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00011B);
    }
    index = hn->mvInf.frameRate;
    if (index != 0) {
        *rate = SFTIM_prate[index];
    }
    return 0;
}

int SFD_GetPlayFps(SfdPly *hn, int *out);


// src: DW4 src/cri/sftim.c SFTIM_IsGetFrmTime
int SFTIM_IsGetFrmTime(void *sfd, SfdFrameInfo *frm) {
    SfdPly *hn = sfd;
    if (frm == 0) {
        return 0;
    }
    return SFTIM_IsGetFrmTimeTunit(hn, frm->time, frm->unit);
}

int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit);

int SFD_OutDispSync(SfdPly *hn, int a, int b);

int SFD_IsDrawTime(SfdPly *hn, int time, int unit, int *verdict);

void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay);

void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);

void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

int SFTIM_IsVideoTerm(void *sfd);

void SFTIM_SetSpeed(void *sfd, int value);

int SFTIM_GetSpeed(void *sfd);


// src: DW4 src/cri/sftim.c SFTMR_InitTsum
void SFTMR_InitTsum(SfdTsum *tsum) {
    SfdTsum *stat = tsum;
    stat->sum = 0;
    stat->min = 0x7FFFFFFFFFFFFFFFL;
    stat->max = 0;
    stat->count = 0;
}


// src: DW4 src/cri/sftim.c SFTMR_AddTsum
void SFTMR_AddTsum(SfdTsum *tsum, long time) {
    SfdTsum *stat = tsum;
    stat->sum += time;
    stat->min = (time < stat->min) ? time : stat->min;
    stat->max = (stat->max < time) ? time : stat->max;
    stat->count++;
}
