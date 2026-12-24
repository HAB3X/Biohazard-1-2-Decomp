// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim.c */
/* CRI Sofdec clock (SFTIM): the movie's time, time codes, frame rates and the time statistics (SFTMR).
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

typedef void (*SfdTcFn)(int rate, SfdTimeCode *tc, int *time, int *unit);

extern SfdTcFn sftim_tc2time[][2];
int sftim_IsAudioStagnant(SfdPly *hn);
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);
void sftim_UpdateTime(SfdPly *hn);
void sftim_Tc2TimeN(unsigned int rate, SfdTimeCode *tc, int *ticks, int *out_rate);
void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);
void sftim_AddExtClock(SfdPly *hn, int pos, int rate);

/* Sets up the clock part of the library. `vrate` is the number of screen refreshes in 1,000 seconds (59,940 for
   NTSC).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_Init
void SFTIM_Init(SfdTimLib *lib, int vrate) {
    lib->vcount = 0;
    lib->rsv = 0;
    lib->vrate = vrate;
}

/* Would shut the clock part of the library down; nothing to do.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_Finish
void SFTIM_Finish(SfdTimLib *lib) {
}

/* Says whether a movie's sound has stood still for too long; if so, that is also reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_IsStagnant
int SFTIM_IsStagnant(void *sfd) {
    SfdPly *hn = sfd;
    if (sftim_IsAudioStagnant(hn) != 0) {
        SFLIB_SetErr(hn, 0xFF000222);
        return 1;
    }
    return 0;
}

/* Gives a movie's time, counted from the movie's beginning, as a count and how many of it make a second. Out: 0, or
   an error. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_GetTime
int SFD_GetTime(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000121);
    }
    return SFTIM_GetTimeSub(hn, time, unit);
}

/* Gives a movie's time counted from where playing started (after a jump, not the movie's beginning). An invalid
   decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_GetTimeAfterSeek
int SFD_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit) {
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000127);
    }
    return sfdtim_GetTimeAfterSeek(hn, time, unit);
}

/* Gives the time counted from where playing started.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sfdtim_GetTimeAfterSeek
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit) {
    return SFTIM_GetTime(hn, time, unit);
}

/* Gives the time read from the clock this instant, not the value kept at the last round. An invalid decoder record
   is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_GetNowTime
int SFD_GetNowTime(SfdPly *hn, int *time, int *unit) {
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000128);
    }
    return SFTIM_GetNowTime(hn, time, unit);
}

/* The clock source for a movie that keeps no time: answers -2 while the movie plays. Out: 0.
   Games: Both games.
   Versions: Japanese. */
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

/* The clock source for a movie timed by the game's own picture count: answers -1 when the movie is not playing, and
   leaves the values alone while it is. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_GetTimeUfrm
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit) {
    SFTIM_ChkRegularTime(sfd, time, unit);
    return 0;
}

/* Checks that a movie is in a state that has a time (playing or ended, or failed from either). If not, the time is
   set to -1. Out: 1 when it has a time.
   Games: Both games.
   Versions: Japanese. */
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

/* Compares two times that may be counted in different units.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_CmpTime
int SFD_CmpTime(int num0, int den0, int num1, int den1) {
    return UTY_CmpTime(num0, den0, num1, den1);
}

/* Reads the clock afresh for a decoder, unless a setting leaves that to the library. Out: 0. An invalid decoder
   record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_UpdateTimeHn (the same bytes as this function, under the donor's name)
int SFD_UpdateTime(void *sfd) {
    SfdPly *hn = sfd;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF00012A);
    }
    if (SFSET_GetCond(hn, 71) == 1) {
        return 0;
    }
    sftim_UpdateTime(hn);
    return 0;
}

/* Turns a time code (hours, minutes, seconds, picture number) into a time, using the function for its picture rate
   and for whether it uses drop-frame counting. A rate with no function is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_Tc2Time
void SFTIM_Tc2Time(SfdTimeCode *tc, int *time, int *unit) {
    int type = tc->rate;
    int context = SFTIM_prate[type];
    SfdTcFn handler = sftim_tc2time[type][tc->drop];
    if (handler == 0) {
        SFLIB_SetErr(0, 0xFF000221);
        *time = 0;
        *unit = 1;
        return;
    }
    handler(context, tc, time, unit);
}

/* Turns a plain time code at 23.976 pictures a second into a time in thousandths of a picture, counting 24 to the
   second.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_Tc2Time23N
void sftim_Tc2Time23N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(24000, tc, ticks, out_rate);
    *out_rate = rate;
}

/* Turns a plain time code at 29.97 pictures a second into a time in thousandths of a picture, counting 30 to the
   second.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_Tc2Time29N
void sftim_Tc2Time29N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(30000, tc, ticks, out_rate);
    *out_rate = rate;
}

/* Turns a plain time code at 59.94 pictures a second into a time in thousandths of a picture, counting 60 to the
   second.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_Tc2Time59N
void sftim_Tc2Time59N(int rate, SfdTimeCode *tc, int *ticks, int *out_rate) {
    sftim_Tc2TimeN(60000, tc, ticks, out_rate);
    *out_rate = rate;
}

/* Turns a drop-frame time code at 23.976 pictures a second into a time in thousandths of a picture, allowing for the
   picture numbers that are left out each minute.
   likely: sftim_Tc2Time23D (high; DW4's constants and shape, without its field term)
   Games: Both games.
   Versions: Japanese. */
void convert_timecode_24_base(int rate, SfdTimeCode *tc, int *ticks,
                                                                     int *out_rate) {
    int minute, fromSeconds, fromHoursMinutes, frames;

    minute = tc->minute;
    fromHoursMinutes = tc->hour * 86292 + minute * 1438;
    frames = tc->frame + tc->add;
    fromSeconds = (tc->second * 12 + minute / 10) * 2;
    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

/* Turns a drop-frame time code at 29.97 pictures a second into a time in thousandths of a picture, allowing for the
   picture numbers that are left out each minute.
   likely: sftim_Tc2Time29D (high; DW4's constants and shape, without its field term)
   Games: Both games.
   Versions: Japanese. */
void convert_timecode_30_base(int rate, SfdTimeCode *tc, int *ticks,
                                                                     int *out_rate) {
    int minute, fromSeconds, fromHoursMinutes, frames;

    minute = tc->minute;
    fromHoursMinutes = tc->hour * 107892 + minute * 1798;
    frames = tc->frame + tc->add;
    fromSeconds = (tc->second * 15 + minute / 10) * 2;
    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

/* Turns a drop-frame time code at 59.94 pictures a second into a time in thousandths of a picture, allowing for the
   picture numbers that are left out each minute.
   likely: sftim_Tc2Time59D (high; DW4's constants and shape, without its field term)
   Games: Both games.
   Versions: Japanese. */
void convert_timecode_60_base(int rate, SfdTimeCode *tc, int *ticks,
                                                                     int *out_rate) {
    /* match: some other orders of these declarations swap registers. */
    int frames = tc->frame + tc->add;
    int hour = tc->hour;
    int second = tc->second;
    int minute = tc->minute;
    int fromSeconds = (second * 30 + minute / 10) * 2;
    int fromHoursMinutes = hour * 215892 + minute * 3598;

    *ticks = (fromSeconds + fromHoursMinutes + frames) * 1000;
    *out_rate = rate;
}

/* The clock's part of a pause. Pausing and carrying on need nothing here; stepping a paused movie on by one picture
   moves the clocks on by one picture's length.
   Games: Both games.
   Versions: Japanese. */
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

/* Gives the length of one picture as a time; 0 while the picture rate is not known.
   Games: Both games.
   Versions: Japanese. */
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

/* Gives the movie's picture rate in pictures per 1,000 seconds (29,970 for 29.97 a second); -1 while it is not
   known. Out: 0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFD_GetFps
int SFD_GetFps(void *sfd, int *rate) {
    SfdPly *hn = sfd;
    int index;
    *rate = -1;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF00011B);
    }
    index = hn->mvInf.frameRate;
    if (index != 0) {
        *rate = SFTIM_prate[index];
    }
    return 0;
}

/* Says whether the time to hand a picture out has come.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_IsGetFrmTime
int SFTIM_IsGetFrmTime(void *sfd, SfdFrameInfo *frm) {
    SfdPly *hn = sfd;
    if (frm == 0) {
        return 0;
    }
    return SFTIM_IsGetFrmTimeTunit(hn, frm->time, frm->unit);
}

/* Clears one timing statistic.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTMR_InitTsum
void SFTMR_InitTsum(SfdTsum *tsum) {
    SfdTsum *stat = tsum;
    stat->sum = 0;
    stat->min = 0x7FFFFFFFFFFFFFFFL;
    stat->max = 0;
    stat->count = 0;
}

/* Adds one measured time to a statistic: the sum, the shortest, the longest and the count.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTMR_AddTsum
void SFTMR_AddTsum(SfdTsum *tsum, long time) {
    SfdTsum *stat = tsum;
    stat->sum += time;
    stat->min = (time < stat->min) ? time : stat->min;
    stat->max = (stat->max < time) ? time : stat->max;
    stat->count++;
}

typedef struct {
    char pad0[0x260];
    int unk260;
    char pad264[8];
    int unk26C;
    void *unk270;
    void *unk274;
} SfTimCnt;

/* Counts one picture shown by the game, for a movie timed by the game's own picture count, and asks for a round.
   Out: 0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
int request_movie_clock_step(SfdPly *hn) {
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000122);
    }
    tim = &hn->tim;
    tim->usr_frm_sync++;
    hn->pending = 1;
    return 0;
}

/* Tells the decoder the time of the picture now on screen, counts it, and asks for a round. Out: 0. An invalid
   decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
int Sofdec_publish_display_sync(SfdPly *hn, int time, int unit) {
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000125);
    }
    tim = &hn->tim;
    tim->disp_sync_unit = unit;
    tim->disp_sync_time = time;
    tim->disp_sync_cnt++;
    hn->pending = 1;
    return 0;
}
