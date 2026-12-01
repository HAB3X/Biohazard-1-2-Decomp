// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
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


// src: DW4 src/cri/sftim.c SFTIM_InitTtu
void SFTIM_InitTtu(SfdTimeRec *rec, int time) {
    rec->valid = 0;
    SFTIM_InitTcode(&rec->tc);
    rec->time = time;
    rec->unit = 1;
}

void SFTIM_InitTcode(SfdTimeCode *tc);


// src: DW4 src/cri/sftim.c SFTIM_UpdateItime
void SFTIM_UpdateItime(SfdTim *tim, int now) {
    int last = tim->last;
    int d;
    int largest;
    int smallest;
    int estimate;
    int adjust;
    if (last == -5) {
        tim->last = now;
        return;
    }
    d = now - last;
    if (d == 0) {
        return;
    }
    largest = tim->largest;
    smallest = tim->smallest;
    estimate = tim->estimate;
    tim->last = now;
    tim->largest = (d < largest) ? largest : d;
    tim->smallest = (smallest < d) ? smallest : d;
    if (estimate == 0x7FFFFFFF) {
        tim->estimate = d;
    } else if (d >= estimate) {
        tim->estimate = d;
    } else {
        adjust = (estimate - d) / 8;
        if (adjust != 0) {
            tim->estimate = estimate - adjust;
        } else {
            tim->estimate = d;
        }
    }
}


// src: DW4 src/cri/sftim.c SFTIM_GetNextItime
int SFTIM_GetNextItime(SfdTim *tim, int now) {
    int last = tim->last;
    int soon = last + tim->estimate;
    int late = last + tim->largest;
    int deadline;
    if (now < soon) {
        deadline = soon;
    } else if (now < late) {
        deadline = late;
    } else {
        deadline = 0x7FFFFFFF;
    }
    return deadline;
}

void SFTIM_VbIn(void);

void sftim_HnVbIn(SfdPly *hn);


// src: DW4 src/cri/sftim.c sftim_CntupHnVbIn
void sftim_CntupHnVbIn(SfdPly *hn) {
    SfdTim *tim = &hn->tim;
    if (sftim_IsTimeIncre(hn)) {
        tim->stream_pos += tim->speed;
    }
    if (sftim_IsVbinStIncre(hn, tim)) {
        *(volatile int *)&tim->count += tim->speed;
    }
}


// src: DW4 src/cri/sftim.c sftim_IsTimeIncre
int sftim_IsTimeIncre(SfdPly *hn) {
    /* matching construct: manual — taking the sub-block address up front and testing with early returns gives retail's register use */
    SfdPlyInf *inf = &hn->plyInf;
    if (hn->stat != 4) {
        return 0;
    }
    if (hn->pause != 0) {
        return 0;
    }
    return inf->bpaActive == 0;
}

int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim);

void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);


// src: DW4 src/cri/sftim.c sftim_GetVtimeTmr
void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate) {
    SfdTimLib *lib = &sfd_lib.tim;
    if (SFSET_GetCond(hn, 71) == 1) {
        *pos = tim->stream_pos - tim->chg_base;
        *rate = lib->vrate;
    } else {
        *pos = *(volatile int *)&tim->decoded_pos - tim->chg_base;
        *rate = *(volatile int *)&tim->rate;
    }
}

int SFTIM_IsStagnant(void *sfd);

int sftim_IsAudioStagnant(SfdPly *hn);

int SFTIM_GetAudioStartSample(void *timp, int scale);

int SFTIM_GetVideoStartSample(SfdTim *tim, int scale, int *valid);

void SFTIM_SetStartTime(SfdTim *tim, int a, int b);

int SFD_GetTime(void *sfd, int *time, int *unit);


// src: DW4 src/cri/sftim.c SFTIM_GetTimeSub
int SFTIM_GetTimeSub(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    SfdTimeRec *rec = &hn->tim.vofst;
    SfdTim *tim = &hn->tim;
    int r = sfdtim_GetTimeAfterSeek(hn, time, unit);
    int k = *unit;
    if (k == 1) return r;
    if (k == tim->astart_sfreq) {
        *time += tim->astart_smpl;
    } else if (rec->valid != 0) {
        *time += UTY_MulDiv(rec->time, k, rec->unit);
    }
    return r;
}

int SFD_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int SFTIM_GetTime(void *sfd, int *time, int *unit);

int SFD_GetNowTime(SfdPly *hn, int *time, int *unit);

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

int sftim_GetTimeNone(void *sfd, int *time, int *unit);

int sftim_GetTimeVsync(void *sfd, int *time, int *unit);

int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);

int sftim_GetTimeExtClock(void *sfd, int *time, int *unit);

int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit);

int SFD_OutUsrFrmSync(SfdPly *hn);

int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn);

int SFD_CmpTime(int num0, int den0, int num1, int den1);

int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn);

int SFD_SetExtClockFn(void *sfd, int (*get)(int ctx, int *time, int *unit), int wrap, int ctx);

int SFD_UpdateTime(void *sfd);

int sftim_UpdateTimeHn(SfdPly *hn);


// src: DW4 src/cri/sftim.c sftim_UpdateTime
void sftim_UpdateTime(SfdPly *hn) {
    SfdTim *tim = &hn->tim;
    int pos;
    int rate;
    SFTIM_GetNowTime(hn, &pos, &rate);
    if (tim->cached_pos != pos || tim->cached_rate != rate) {
        sftim_ResetVtimeTmr(hn, tim);
        tim->cached_pos = pos;
        tim->cached_rate = rate;
    }
    hn->pending = 1;
}


// src: DW4 src/cri/sftim.c SFTIM_SetTimeFn
void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index) {
    SfdPly *hn = sfd;
    /* matching construct: manual — stepping the object pointer by `index` words (a0 += index*4) is retail's address order */
    hn = (SfdPly *)((int *)hn + index);
    hn->tim.timefn[0] = fn;
}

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

int SFD_GetPlayFps(SfdPly *hn, int *out);

int SFTIM_IsGetFrmTime(void *sfd, SfdFrameInfo *frm);

int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit);

int SFD_OutDispSync(SfdPly *hn, int a, int b);

int SFD_IsDrawTime(SfdPly *hn, int time, int unit, int *verdict);

void SFTIM_IsExecTime(SfdPly *hn, int time, int unit, int *decision, int delay);


// src: DW4 src/cri/sftim.c sftim_IsTakeOffExecTime
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision) {
    SfdTim *tim = &hn->tim;
    SfdTimLib *lib = &sfd_lib.tim;
    if (*(volatile int *)&tim->count < 0) {
        tim->count = 0;
        *decision = 1;
    } else if (UTY_CmpTime(time, unit, tim->count, lib->vrate) != 0) {
        *decision = 1;
    } else {
        *decision = 0;
    }
}


// src: DW4 src/cri/sftim.c sftim_IsGrExecTime
void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref) {
    float margin = (float)hn->cond[46];
    SfdTim *tim = &hn->tim;
    int limit;
    if (ref + margin < t) {
        *decision = 0;
        return;
    }
    if (t <= ref - margin) {
        *decision = 1;
        if (tim->sync_time == t || tim->sync_pending == t)
            return;
        tim->sync_pending = t;
        tim->sync_count++;
        return;
    }
    limit = 0;
    if (sfd_lib.tim.vrate == 0xEA24 && hn->mvInf.frameRate < 3)
        limit = tim->speed == 1000;
    if (limit >= tim->sync_count)
        *decision = tim->sync_last;
    else if (ref < t)
        *decision = 0;
    else
        *decision = 1;
    tim->sync_count = 0;
    tim->sync_time = t;
    tim->sync_last = *decision;
}


// src: DW4 src/cri/sftim.c SFTIM_IsVideoTerm
int SFTIM_IsVideoTerm(void *sfd) {
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    int base = tim->base;
    int frames = tim->base_frames;
    int first;
    int second;
    if (hn->plyInf.numTotalDec == 0) {
        return 1;
    }
    if (base == -5) {
        return 0;
    }
    SFTIM_GetTime(hn, &first, &second);
    return UTY_CmpTime(base + frames * 2000 / 59940, frames, first, second) != 0;
}


// src: DW4 src/cri/sftim.c SFTIM_SetSpeed
void SFTIM_SetSpeed(void *sfd, int value) {
    SfdPly *hn = sfd;
    hn->tim.speed = value;
}


// src: DW4 src/cri/sftim.c SFTIM_GetSpeed
int SFTIM_GetSpeed(void *sfd) {
    SfdPly *hn = sfd;
    return hn->tim.speed;
}

void SFTMR_InitTsum(SfdTsum *tsum);

void SFTMR_AddTsum(SfdTsum *tsum, long time);
