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

int sftim_IsAudioStagnant(SfdPly *hn);

int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

int sftim_GetTimeNone(void *sfd, int *time, int *unit);

int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);

int sftim_UpdateTimeHn(SfdPly *hn) __asm__("SFD_UpdateTime");

int sftim_UpdateTimeHn(SfdPly *hn);

void sftim_UpdateTime(SfdPly *hn);

void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);

void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);

void sftim_AddExtClock(SfdPly *hn, int pos, int rate);

#define EMPTY_MACRO() do { } while (0)

// src: DW4 src/cri/sftim.c SFTIM_Init
void SFTIM_Init(SfdTimLib *lib, int vrate)  {
    EMPTY_MACRO();
    lib->vcount = 0;
    lib->rsv = 0;
    lib->vrate = vrate;
}

// src: DW4 src/cri/sftim.c SFTIM_Finish
void SFTIM_Finish(SfdTimLib *lib)  {
}

// src: DW4 src/cri/sftim.c SFTIM_IsStagnant
int SFTIM_IsStagnant(void *sfd)  {
    SfdPly *hn = sfd;
    if (sftim_IsAudioStagnant(hn) != 0) {
        sfd_ReportError(hn, 0xFF000222);
        return 1;
    }
    return 0;
}

int sftim_IsAudioStagnant(SfdPly *hn);

// src: DW4 src/cri/sftim.c SFD_GetTime
int SFD_GetTime(void *sfd, int *time, int *unit)  {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000121);
    }
    return SFTIM_GetTimeSub(hn, time, unit);
}

int SFTIM_GetTimeSub(void *sfd, int *time, int *unit);

// src: DW4 src/cri/sftim.c SFD_GetTimeAfterSeek
int SFD_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit)  {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000127);
    }
    return sfdtim_GetTimeAfterSeek(hn, time, unit);
}

// src: DW4 src/cri/sftim.c sfdtim_GetTimeAfterSeek
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit)  {
    SFTIM_GetTime(hn, time, unit);
}

int SFTIM_GetTime(void *sfd, int *time, int *unit);

// src: DW4 src/cri/sftim.c SFD_GetNowTime
int SFD_GetNowTime(SfdPly *hn, int *time, int *unit)  {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000128);
    }
    return SFTIM_GetNowTime(hn, time, unit);
}

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

// src: DW4 src/cri/sftim.c sftim_GetTimeNone
int sftim_GetTimeNone(void *sfd, int *time, int *unit)  {
    SfdPly *hn = sfd;

    if (SFTIM_ChkRegularTime(hn, time, unit) == 0) {
        return 0;
    }
    *time = -2;
    *unit = 1;
    return 0;
}

// src: DW4 src/cri/sftim.c sftim_GetTimeUfrm
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit)  {
    SFTIM_ChkRegularTime(sfd, time, unit);
    return 0;
}

// src: DW4 src/cri/sftim.c SFTIM_ChkRegularTime
int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit)  {
    SfdPly *hn = sfd;
    int state = hn->stat;
    if ((state != 4) && (state != -4) && (state != 6) && (state != -6)) {
        *time = -1;
        *unit = 1;
        return 0;
    }
    return 1;
}

// src: DW4 src/cri/sftim.c SFD_CmpTime
int SFD_CmpTime(int num0, int den0, int num1, int den1)  {
    return UTY_CmpTime(num0, den0, num1, den1);
}

int SFD_UpdateTime(void *sfd);

// src: DW4 src/cri/sftim.c sftim_UpdateTimeHn
int sftim_UpdateTimeHn(SfdPly *hn)  {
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

// src: DW4 src/cri/sftim.c SFTIM_Tc2Time
void SFTIM_Tc2Time(SfdTimeCode *tc, int *time, int *unit)  {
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
void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate)  {
    sftim_Tc2TimeN(24000, tc, ticks, out_rate);
    *out_rate = rate;
}

// src: DW4 src/cri/sftim.c sftim_Tc2Time29N
void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate)  {
    sftim_Tc2TimeN(30000, tc, ticks, out_rate);
    *out_rate = rate;
}

// src: DW4 src/cri/sftim.c sftim_Tc2Time59N
void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate)  {
    sftim_Tc2TimeN(60000, tc, ticks, out_rate);
    *out_rate = rate;
}

// src: DW4 src/cri/sftim.c SFTIM_Pause
/* Drop-frame time code at 23.976 frames a second, in ticks of 1/1000 frame. */
/* likely: sftim_Tc2Time23D (high; DW4's constants and shape, without its field term) */
void convert_movie_timecode_with_24_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    int minute, fromSeconds, fromHoursMinutes, frames;

    minute = tc->minute;
    fromHoursMinutes = tc->hour * 86292 + minute * 1438;
    frames = tc->frame + tc->add;
    fromSeconds = (tc->second * 12 + minute / 10) * 2;
    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

/* Drop-frame time code at 29.97 frames a second. */
/* likely: sftim_Tc2Time29D (high; DW4's constants and shape, without its field term) */
void convert_movie_timecode_with_30_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    int minute, fromSeconds, fromHoursMinutes, frames;

    minute = tc->minute;
    fromHoursMinutes = tc->hour * 107892 + minute * 1798;
    frames = tc->frame + tc->add;
    fromSeconds = (tc->second * 15 + minute / 10) * 2;
    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

/* Drop-frame time code at 59.94 frames a second. */
/* likely: sftim_Tc2Time59D (high; DW4's constants and shape, without its field term) */
void convert_movie_timecode_with_60_base_minute_correction_candidate(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    /* match: the declaration order; other orders swap the registers */
    int frames = tc->frame + tc->add;
    int hour = tc->hour;
    int second = tc->second;
    int minute = tc->minute;
    int fromSeconds = (second * 30 + minute / 10) * 2;
    int fromHoursMinutes = hour * 215892 + minute * 3598;

    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

void SFTIM_Pause(void *sfd, unsigned int kind)  {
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
void SFTIM_GetTimeOneFrmVideo(void *sfd, int *scale, int *rate)  {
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
int SFD_GetFps(void *sfd, int *rate)  {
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

// src: DW4 src/cri/sftim.c SFTIM_IsGetFrmTime
int SFTIM_IsGetFrmTime(void *sfd, SfdFrameInfo *frm)  {
    SfdPly *hn = sfd;
    if (frm == 0) {
        return 0;
    }
    return SFTIM_IsGetFrmTimeTunit(hn, frm->time, frm->unit);
}

int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit);

// src: DW4 src/cri/sftim.c SFTMR_InitTsum
void SFTMR_InitTsum(SfdTsum *tsum)  {
    SfdTsum *stat = tsum;
    stat->sum = 0;
    stat->min = 0x7FFFFFFFFFFFFFFFL;
    stat->max = 0;
    stat->count = 0;
}

// src: DW4 src/cri/sftim.c SFTMR_AddTsum
void SFTMR_AddTsum(SfdTsum *tsum, long time)  {
    SfdTsum *stat = tsum;
    stat->sum += time;
    stat->min = (time < stat->min) ? time : stat->min;
    stat->max = (stat->max < time) ? time : stat->max;
    stat->count++;
}

/* The timer's counters in a handle (at 0xCC0). */
typedef struct {
    char pad0[0x260];
    int unk260;
    char pad264[8];
    int unk26C;
    void *unk270;
    void *unk274;
} SfTimCnt;

int request_movie_clock_counter_step_and_pending_work_candidate(SfdPly *hn)  {
    SfTimCnt *t;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000122);
    }
    t = (SfTimCnt *)((char *)hn + 0xCC0);
    t->unk260++;
    *(int *)((char *)hn + 0x44) = 1;
    return 0;
}

int Sofdec_publish_requested_picture_pair_sequence_and_pending_candidate(SfdPly *hn, void *a, void *b)  {
    SfTimCnt *t;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000125);
    }
    t = (SfTimCnt *)((char *)hn + 0xCC0);
    t->unk274 = b;
    t->unk270 = a;
    t->unk26C++;
    *(int *)((char *)hn + 0x44) = 1;
    return 0;
}
