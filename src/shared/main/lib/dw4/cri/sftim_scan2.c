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

void SFTIM_InitTcode(SfdTimeCode *tc);

void sftim_CntupHnVbIn(SfdPly *hn);

int sftim_IsTimeIncre(SfdPly *hn);

int sftim_IsVbinStIncre(SfdPly *hn, SfdTim *tim);

void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);

void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate);

int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

void sftim_UpdateTime(SfdPly *hn);

void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision);

void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref);

// src: DW4 src/cri/sftim.c SFTIM_InitTtu
void SFTIM_InitTtu(SfdTimeRec *rec, int time)  {
    rec->valid = 0;
    SFTIM_InitTcode(&rec->tc);
    rec->time = time;
    rec->unit = 1;
}

void SFTIM_InitTcode(SfdTimeCode *tc);

// src: DW4 src/cri/sftim.c SFTIM_UpdateItime
void SFTIM_UpdateItime(SfdTim *tim, int now)  {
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
int SFTIM_GetNextItime(SfdTim *tim, int now)  {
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

// src: DW4 src/cri/sftim.c sftim_CntupHnVbIn
void sftim_CntupHnVbIn(SfdPly *hn)  {
    SfdTim *tim = &hn->tim;
    if (sftim_IsTimeIncre(hn)) {
        tim->stream_pos += tim->speed;
    }
    if (sftim_IsVbinStIncre(hn, tim)) {
        *(volatile int *)&tim->count += tim->speed;
    }
}

// src: DW4 src/cri/sftim.c sftim_IsTimeIncre
int sftim_IsTimeIncre(SfdPly *hn)  {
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
void sftim_GetVtimeTmr(SfdPly *hn, SfdTim *tim, int *pos, int *rate)  {
    SfdTimLib *lib = &sfd_lib.tim;
    if (SFSET_GetCond(hn, 71) == 1) {
        *pos = tim->stream_pos - tim->chg_base;
        *rate = lib->vrate;
    } else {
        *pos = *(volatile int *)&tim->decoded_pos - tim->chg_base;
        *rate = *(volatile int *)&tim->rate;
    }
}

// src: DW4 src/cri/sftim.c SFTIM_GetTimeSub
int SFTIM_GetTimeSub(void *sfd, int *time, int *unit)  {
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

int sfdtim_GetTimeAfterSeek(SfdPly *hn, int *time, int *unit);

int SFTIM_GetTime(void *sfd, int *time, int *unit);

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

// src: DW4 src/cri/sftim.c sftim_UpdateTime
void sftim_UpdateTime(SfdPly *hn)  {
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
void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index)  {
    SfdPly *hn = sfd;
    /* matching construct: manual — stepping the object pointer by `index` words (a0 += index*4) is retail's address order */
    hn = (SfdPly *)((int *)hn + index);
    hn->tim.timefn[0] = fn;
}

// src: DW4 src/cri/sftim.c sftim_IsTakeOffExecTime
void sftim_IsTakeOffExecTime(SfdPly *hn, int time, int unit, int *decision)  {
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
void sftim_IsGrExecTime(SfdPly *hn, int *decision, float t, float ref)  {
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
int SFTIM_IsVideoTerm(void *sfd)  {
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
void SFTIM_SetSpeed(void *sfd, int value)  {
    SfdPly *hn = sfd;
    hn->tim.speed = value;
}

// src: DW4 src/cri/sftim.c SFTIM_GetSpeed
int SFTIM_GetSpeed(void *sfd)  {
    SfdPly *hn = sfd;
    return hn->tim.speed;
}

void SFTIM_InitTcode(SfdTimeCode *tc) {
    tc->rate = 0;
    tc->drop = 0;
    tc->hour = 0;
    tc->minute = 0;
    tc->second = 0;
    tc->frame = 0;
    tc->add = 0;
}

int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit);

/* The time of the external clock: the clock the user hooked in, summed over its reads while the movie runs.
   The same code as DW4's sftim_GetTimeExtClock, without the clock's wrap value. */
// src: DW4 src/cri/sftim.c sftim_GetTimeExtClock
int query_external_movie_clock_with_optional_delta_accumulation_candidate(void *sfd, int *time, int *unit)
{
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
    if (sftim_IsTimeIncre(hn) != 0 && (*(volatile int *)&tim->clock_last) != -5) {
        (*(volatile int *)&tim->decoded_pos) += now - (*(volatile int *)&tim->clock_last);
    }
    tim->clock_last = now;
    (*(volatile int *)&tim->rate) = rate;
    *time = (*(volatile int *)&tim->decoded_pos);
    *unit = tim->rate;
    return ret;
}

void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index);
void SFTIM_InitTtu(SfdTimeRec *rec, int time);
int sftim_GetTimeNone(void *sfd, int *time, int *unit);
int sftim_GetTimeVsync(void *sfd, int *time, int *unit);
int sftim_GetTimeUfrm(void *sfd, int *time, int *unit);

/* Sets a movie's clock to its start: the six clock sources (none, vsync, the user's, frame count, a user clock,
   an external clock), empty time records and the sync history. The same code as DW4's SFTIM_InitHn, which also
   sets a time code and a wrap value. */
// src: DW4 src/cri/sftim.c SFTIM_InitHn
void Sofdec_initialize_clock_callbacks_rational_records_and_prediction_state_candidate(void *sfd, SfdTim *tim)
{
    SfdPly *hn = sfd;
    int i;

    SFTIM_SetTimeFn(hn, sftim_GetTimeNone, 0);
    SFTIM_SetTimeFn(hn, sftim_GetTimeVsync, 1);
    SFTIM_SetTimeFn(hn, 0, 2);
    SFTIM_SetTimeFn(hn, sftim_GetTimeUfrm, 3);
    SFTIM_SetTimeFn(hn, 0, 4);
    SFTIM_SetTimeFn(hn, query_external_movie_clock_with_optional_delta_accumulation_candidate, 5);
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
