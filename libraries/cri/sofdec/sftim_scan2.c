// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sftim_scan2.c */
/* CRI Sofdec clock: its start values, the clock sources and the choice of the frame to show. The casts to volatile
   stand for members that the vertical blank interrupt changes; SfdTim does not declare them so.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sftim_GetTimeExtClock query_external_movie_clock_with_optional_delta_accumulation_candidate
#define SFTIM_InitHn Sofdec_initialize_clock_callbacks_rational_records_and_prediction_state_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

void SFTIM_InitTcode(SfdTimeCode *tc);
int sftim_IsTimeIncre(SfdPly *hn);
int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim);
void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);
int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);
int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);
int sftim_GetTimeNone(void *sfd, int *time, int *unit);
int sftim_GetTimeVsync(void *sfd, int *time, int *unit);
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);

/* Clears a movie time record: its count and its time code (hours, minutes, seconds, pictures). It stores the given
   value as the record's time, with 1 as its unit.
   Name: from Digimon World 4's decomp. Runs when a movie is opened (SFTIM_InitHn), when its header is read, and when
   two movie files are joined end to end.
   Games: Both games; File 2 also has its own copy in SFTIM_InitTtu_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_InitTtu
void SFTIM_InitTtu(SfdTimeRec *rec, int time) {
    rec->valid = 0;
    SFTIM_InitTcode(&rec->tc);
    rec->time = time;
    rec->unit = 1;
}

/* Notes the time of a stand-alone picture (one stored whole, not as changes from the pictures around it, so the decoder
   can start again from it). It keeps the longest and shortest gaps between such pictures and a running estimate of the
   usual gap. The skip decision uses these to know how long it is until the next stand-alone picture, the next safe
   place to catch up by skipping.
   Name: from Digimon World 4's decomp. The decoder calls it while a movie plays, when it checks whether it is running
   late (sfmpv_IsLate).
   Games: Both games.
   Versions: Japanese. */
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

/* Says when the next stand-alone picture (one stored whole; see SFTIM_UpdateItime) is to be expected: after the usual
   gap; failing that, after the longest gap seen; failing that, never.
   Name: from Digimon World 4's decomp. The decoder calls it while a movie plays, when it checks whether it is running
   late (sfmpv_IsLate).
   Games: Both games.
   Versions: Japanese. */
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

/* Moves one decoder's clocks on at a screen refresh, by the playing speed, when its movie's time is running.
   Name: CRI's, from Monster Hunter's symbol list. Runs on every screen refresh (60 a second) for each open movie
   (sftim_HnVbIn).
   Games: Both games.
   Versions: Japanese. */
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

/* Says whether a movie's time is running: it is playing, not paused, and not waiting for data.
   Name: CRI's, from Monster Hunter's symbol list. Runs on every screen refresh while a movie is open, and on each
   reading of a game-driven clock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_IsTimeIncre
int sftim_IsTimeIncre(SfdPly *hn) {
    /* Code note: the record's place is worked out before the tests, as in the original program. */
    SfdPlyInf *inf = &hn->plyInf;
    if (hn->stat != 4) {
        return 0;
    }
    if (hn->pause != 0) {
        return 0;
    }
    return inf->bpaActive == 0;
}

/* Says how long the movie's time has stood still, counted by the screen refreshes or by the game's own clock,
   according to a setting.
   Name: CRI's, from Monster Hunter's symbol list. sftim_IsAudioStagnant asks it while a movie plays.
   Games: Both games.
   Versions: Japanese. */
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

/* Gives the time counted from the movie's beginning: the time since playing started, plus the place in the movie
   where the sound or the pictures began.
   Name: CRI's, from Monster Hunter's symbol list. The game's time reading (SFD_GetTime) and the movie player's end-time
   check use it while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_GetTimeSub
int SFTIM_GetTimeSub(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    SfdTimeRec *rec = &hn->tim.vofst;
    SfdTim *tim = &hn->tim;
    int r = sfdtim_GetTimeAfterSeek(hn, time, unit);
    int k = *unit;
    if (k == 1) {
        return r;
    }
    if (k == tim->astart_sfreq) {
        *time += tim->astart_smpl;
    } else if (rec->valid != 0) {
        *time += UTY_MulDiv(rec->time, k, rec->unit);
    }
    return r;
}

/* Reads the clock and keeps the value. When it has changed, the measure of how long it has stood still starts again.
   Name: CRI's, from Monster Hunter's symbol list. Runs on every screen refresh (60 a second) while a movie is open
   (sftim_HnVbIn).
   Games: Both games.
   Versions: Japanese. */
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

/* Registers the reading function for one of the six kinds of clock a movie can follow (0 none, 1 the screen refresh, 3
   the game's own count of pictures, 2 the sound, set by the sound part, 4 a reading function the game hands in, 5 a
   clock of the game's own).
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie is opened (SFTIM_InitHn), and when the game or the
   sound part sets a clock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_SetTimeFn
void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index) {
    SfdPly *hn = sfd;
    /* Code note: the slot number is added to the movie record's start, then the list is read from there; writing
       hn->tim.timefn[index] builds a different program. */
    hn = (SfdPly *)((int *)hn + index);
    hn->tim.timefn[0] = fn;
}

/* Decides whether a picture is due before the movie's clock has started: the first one at once, later ones by the
   screen refreshes counted since.
   Name: from Digimon World 4's decomp. SFTIM_IsExecTime asks it for each picture while a movie starts.
   Games: Both games.
   Versions: Japanese. */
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

/* Decides whether a picture is due when its time is close to the clock's. Clearly early: no. Clearly late: yes.
   Inside the margin (the movie's setting 46, in the same units as the two times), the last decision is repeated for a
   refresh or so, which keeps the pictures evenly spaced when movie and screen run at nearly the same rate.
   Name: from Digimon World 4's decomp. SFTIM_IsExecTime asks it for each picture while a movie plays.
   Games: Both games.
   Versions: Japanese. */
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
        if (tim->sync_time == t || tim->sync_pending == t) {
            return;
        }
        tim->sync_pending = t;
        tim->sync_count++;
        return;
    }
    limit = 0;
    if (sfd_lib.tim.vrate == 0xEA24 && hn->mvInf.frameRate < 3) {
        limit = tim->speed == 1000;
    }
    if (limit >= tim->sync_count) {
        *decision = tim->sync_last;
    } else if (ref < t) {
        *decision = 0;
    } else {
        *decision = 1;
    }
    tim->sync_count = 0;
    tim->sync_time = t;
    tim->sync_last = *decision;
}

/* Says whether the last picture has been on screen for its full time; always yes when nothing was decoded.
   Name: from Digimon World 4's decomp. The picture output asks it at the end of a movie (sfvom_IsTerm), so the movie
   closes only after the last picture has shown.
   Games: Both games.
   Versions: Japanese. */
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

/* Sets the playing speed in thousandths; 1,000 is normal.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the game sets a movie's speed (SFD_SetSpeed).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_SetSpeed
void SFTIM_SetSpeed(void *sfd, int value) {
    SfdPly *hn = sfd;
    hn->tim.speed = value;
}

/* Gives the playing speed in thousandths; 1,000 is normal.
   Name: from Digimon World 4's decomp. The decoder asks it while a movie plays, when it checks whether it is running
   late.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_GetSpeed
int SFTIM_GetSpeed(void *sfd) {
    SfdPly *hn = sfd;
    return hn->tim.speed;
}

/* Clears a time code.
   Name: from Digimon World 4's decomp. SFTIM_InitTtu calls it each time it clears a time record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_InitTcode
void SFTIM_InitTcode(SfdTimeCode *tc) {
    tc->rate = 0;
    tc->drop = 0;
    tc->hour = 0;
    tc->minute = 0;
    tc->second = 0;
    tc->frame = 0;
    tc->add = 0;
}

/* The clock reader (clock kind 5) that follows a clock of the game's own: adds up how far that clock has moved between
   readings, but only while the movie's time is running, so pauses do not count. With no such clock registered it
   answers -2.
   Name: CRI's, from Monster Hunter's symbol list. The library picks it from its list of clock readers (SFTIM_InitHn
   puts it there); no code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c sftim_GetTimeExtClock
int sftim_GetTimeExtClock(void *sfd, int *time, int *unit) {
    SfdPly *hn = sfd;
    SfdTim *tim;
    int ret;
    int now;
    int rate;
    if (SFTIM_ChkRegularTime(hn, time, unit) == 0) {
        return 0;
    }
    tim = &hn->tim;
    if (tim->clock_get == 0) {
        *time = -2;
        *unit = 1;
        return 0;
    }
    ret = tim->clock_get(hn, &now, &rate);
    if (sftim_IsTimeIncre(hn) != 0 && *(volatile int *)&tim->clock_last != -5) {
        *(volatile int *)&tim->decoded_pos += now - *(volatile int *)&tim->clock_last;
    }
    tim->clock_last = now;
    *(volatile int *)&tim->rate = rate;
    *time = *(volatile int *)&tim->decoded_pos;
    *unit = tim->rate;
    return ret;
}

/* Sets a new decoder's clock to its starting state: registers the built-in clock readers, clears every recorded
   time, the end-to-end totals and the lists, sets normal speed, and marks the start counter as not yet running.
   Name: CRI's, from Monster Hunter's symbol list. Runs each time a movie is opened (sfply_InitHn).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sftim.c SFTIM_InitHn
void SFTIM_InitHn(void *sfd, SfdTim *tim) {
    SfdPly *hn = sfd;
    int i;

    SFTIM_SetTimeFn(hn, sftim_GetTimeNone, 0);
    SFTIM_SetTimeFn(hn, sftim_GetTimeVsync, 1);
    SFTIM_SetTimeFn(hn, 0, 2);
    SFTIM_SetTimeFn(hn, sftim_GetTimeUfrm, 3);
    SFTIM_SetTimeFn(hn, 0, 4);
    SFTIM_SetTimeFn(hn, sftim_GetTimeExtClock, 5);
    tim->isSkipFn = 0;
    SFTIM_InitTtu(&tim->cur, 0);
    SFTIM_InitTtu(&tim->state, 0x7FFFFFFF);
    SFTIM_InitTtu(&tim->best, -1);
    SFTIM_InitTtu(&tim->tot, -1);
    SFTIM_InitTtu(&tim->latest, -1);
    SFTIM_InitTtu(&tim->vofst, 0x7FFFFFFF);
    tim->astart_smpl = 0;
    tim->astart_sfreq = 0;
    tim->baseTime = -1;
    tim->ofsTime = -1;
    tim->concat_frmcnt = 0;
    tim->tally.total = 0;
    tim->tally.count = 0;
    for (i = 0; i < 32; i++) {
        tim->tally.history[i] = 0;
    }
    tim->queue.last = 1;
    tim->queue.samples = 0;
    tim->queue.wr = 0;
    tim->queue.rd = 0;
    for (i = 0; i < 32; i++) {
        tim->queue.items[i] = 0;
    }
    tim->base = -5;
    tim->base_frames = 1;
    tim->dec_time = -5;
    tim->dec_unit = 1;
    tim->cached_pos = -5;
    tim->cached_rate = 1;
    tim->last = -5;
    tim->estimate = 0x7FFFFFFF;
    tim->largest = 0;
    tim->smallest = 0x7FFFFFFF;
    tim->usr_frm_sync = 0;
    tim->stream_pos = 0;
    tim->speed = 1000;
    tim->disp_sync_cnt = 0;
    tim->disp_sync_time = 0;
    tim->disp_sync_unit = 1;
    tim->sync_count = 100;
    tim->sync_pending = -1.0f;
    tim->sync_last = 0;
    tim->sync_time = -1.0f;
    *(volatile int *)&tim->count = -1;
    tim->chg_base = *(volatile int *)&tim->stream_pos;
    tim->clock_get = 0;
    *(volatile int *)&tim->clock_last = -5;
    *(volatile int *)&tim->decoded_pos = 0;
    *(volatile int *)&tim->rate = 1;
}
