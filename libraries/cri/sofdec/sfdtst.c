// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdtst.c */
/* CRI Sofdec clock (SFTST): steadies a movie's time against the CPU's timer.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtst.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/string_2.h"
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/stdio_2.h"

/* The column headings (comma-separated) that the developers' record begins with.
   Name: worked out from what it does. */
typedef struct SftstColumns {
    char s[0x112];
} SftstColumns;

extern int sftst_debout_siz;
extern char *sftst_debout_buf;
extern char *sftst_debout_write;
extern char *sftst_debout_round;
SftstColumns sftst_debout_columns = {
    "tst, help_time_sec, help_time_msec, help_time_64, help_time, mt_max, master_time, out_time"
    ",  mt_ot, mtmax_ot,  diff_l_max, diff_l_min, diff_a_max, tst->diff_a_min, pastat, adjmode,"
    " resethist, excesserr, adj_limit, adj_front, adj_rear,  movave_1st, movave_2nd,  adxt_stat"
    " \n\n"
};
extern SfdTst *sftst_last;
extern int sfadxt_stat;

void sftst_ResetHist(SfdTst *tst);
int sftst_CalcMovAve(SfdTst *tst);
void sftst_DebInit(void);
void sftst_DebWrite(SfdTst *tst);

/* Sets up the clock smoother. (The sound's own report of how far it has played moves in jumps; the smoother fills the
   gaps with the processor's timer so pictures are shown evenly.) Starting values: smoothing on, not paused, not yet
   adjusting, kept in step with the sound (adjflg 1). Starting limits: correct a drift of more than 0x412B millionths of
   a second (16,683, about one sixtieth), jump straight to the sound's time when more than 200,000 millionths (0.2
   seconds) off, and average the last 10 differences.
   Runs when the game sets up a movie player with sound (sfadxt_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_Create
void SFTST_Create(SfdTst *p) {
    memset(p, 0, sizeof(SfdTst));
    p->tstflg = 1;
    p->pastat = 0;
    p->adjmode = 0;
    p->adjflg = 1;
    p->count = 10;
    sftst_ResetHist(p);
    p->master_time = 0;
    p->master_unit = 1;
    p->help_time = 0;
    p->help_unit = 1;
    p->out_time = 0;
    p->out_unit = 1;
    p->tolerance = 0x412B;
    p->tolerance_unit = 1000000;
    p->excess = 200000;
    p->excess_unit = 1000000;
    p->adj_start = 0;
    p->adj_start_unit = 1000000;
    p->adj_poff = 0;
    p->adj_poff_unit = 1000000;
    p->base_hlp = -1;
    p->base_out = 0;
    p->mt_max = 0;
    p->adj_limit = 0;
    p->adj_front = 0;
    p->adj_rear = 0;
    p->resethist = 0;
    p->excesserr = 0;
    p->movave_1st = 0;
    p->movave_2nd = 0;
    p->diff_l_max = 0;
    p->diff_l_min = 0;
    p->diff_a_max = 0;
    p->diff_a_min = 0;
    sftst_DebInit();
}

/* Clears the smoother's list of recent differences and counts the reset.
   Runs when the smoother is set up, and while a movie plays whenever the clock is restarted or jumps (SFTST_Calc).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c sftst_ResetHist
void sftst_ResetHist(SfdTst *tst) {
    memset(tst->values, 0, sizeof(tst->values));
    tst->pos = 0;
    tst->resethist = tst->resethist + 1;
}

/* Switches the clock smoother on (1) or off (0).
   Runs when the game sets up a movie player with sound (sfadxt_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_SetTstFlg
void SFTST_SetTstFlg(SfdTst *tst, int value) {
    tst->tstflg = value;
}

/* Sets how far the smoothed time may drift from the sound's time before it is nudged back: a count and the counts that
   make a second. Out: the new count.
   Runs when the game sets up a movie player with sound (sfadxt_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_SetTolerance
long SFTST_SetTolerance(SfdTst *tst, SfdRatio *ratio) {
    tst->tolerance = ratio->num;
    tst->tolerance_unit = ratio->den;
    return tst->tolerance;
}

/* Sets how far the smoothed time may be off before it jumps straight to the sound's time: a count and the counts that
   make a second.
   Runs when the game sets up a movie player with sound (sfadxt_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_SetExcessErr
void SFTST_SetExcessErr(SfdTst *tst, SfdRatio *ratio) {
    tst->excess = ratio->num;
    tst->excess_unit = ratio->den;
}

/* Sets the time added when the smoothed clock first starts: a count and the counts that make a second.
   Runs when the game sets up a movie player with sound (sfadxt_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_SetAdjStart
void SFTST_SetAdjStart(SfdTst *tst, SfdRatio *ratio) {
    tst->adj_start = ratio->num;
    tst->adj_start_unit = ratio->den;
}

/* Sets the time added when the smoothed clock carries on after a pause: a count and the counts that make a second. Out:
   the new count.
   Runs when the game sets up a movie player with sound (sfadxt_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_SetAdjPoff
long SFTST_SetAdjPoff(SfdTst *tst, SfdRatio *ratio) {
    tst->adj_poff = ratio->num;
    tst->adj_poff_unit = ratio->den;
    return tst->adj_poff;
}

/* Sets how many recent differences the smoother averages. A count of 0 or less is ignored.
   Runs when the game sets up a movie player with sound (sfadxt_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_SetMovaveRange
void SFTST_SetMovaveRange(SfdTst *tst, int count) {
    if (count > 0) {
        tst->count = count;
    }
}

/* Pauses the smoothed clock (1) or lets it carry on (0).
   Runs when the movie's sound is paused or carries on (sfadxt_WtPause).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_Pause
void SFTST_Pause(SfdTst *tst, unsigned int pastat) {
    tst->pastat = pastat;
}

/* Sets whether the smoothed time is kept in step with the sound's time (1) or not (0).
   Runs while a movie plays, when the sound decoder checks whether its sound has ended (sfadxt_ChkTermFlg).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_SetAdjFlg
void SFTST_SetAdjFlg(SfdTst *tst, int on) {
    tst->adjflg = on;
}

/* Adds a new difference to the smoother's list, over the oldest one once the list is full. Out: the average of the
   list.
   Runs while a movie plays (SFTST_Calc).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c sftst_UpdateMovAve
int sftst_UpdateMovAve(SfdTst *tst, int value) {
    int *pos = &tst->pos;
    int p = *pos;
    int average;
    tst->values[p % tst->count] = value;
    *pos = p + 1;
    average = sftst_CalcMovAve(tst);
    tst->movave_1st = average;
    tst->movave_2nd = average;
    return average;
}

/* Takes a correction just made off every difference in the smoother's list, so the average matches the corrected clock.
   Runs while a movie plays (SFTST_Calc).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c sftst_ModifyHist
void sftst_ModifyHist(SfdTst *tst, int delta) {
    int i;
    for (i = 0; i < tst->count; i++) {
        tst->values[i] -= delta;
    }
    tst->movave_2nd = sftst_CalcMovAve(tst);
}

/* Gives the average of the smoother's recent differences.
   Runs while a movie plays (sftst_UpdateMovAve, sftst_ModifyHist).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c sftst_CalcMovAve
int sftst_CalcMovAve(SfdTst *tst) {
    int count = tst->count;
    int sum = 0;
    int i;
    for (i = 0; i < count; i++) {
        sum += tst->values[i];
    }
    return sum / count;
}

/* Sets the memory the clock smoother writes its record for developers into.
   Nothing calls it, so the developers' record is never written.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfdtst_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFDEB_InitTst
void SFDEB_InitTst(char *buf, int size) {
    sftst_debout_buf = buf;
    sftst_debout_siz = size;
}

/* Empties the developers' record and writes its column headings (sftst_debout_columns); later lines start again after
   the headings when the memory fills. Without memory for the record it does nothing, which is always so in both games.
   Runs when the smoother is set up (SFTST_Create).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c sftst_DebInit
void sftst_DebInit(void) {
    SftstColumns columns = sftst_debout_columns;

    if (sftst_debout_buf != 0) {
        memset(sftst_debout_buf, 0, sftst_debout_siz);
        sftst_debout_write = sftst_debout_buf;
        strcpy(sftst_debout_write, columns.s);
        sftst_debout_write += strlen(columns.s);
        sftst_debout_round = sftst_debout_write;
    }
}

/* Works out the smoothed movie time. In: `tst`, the smoother; `mt`, the sound's own time; `hlp`, the processor's timer;
   `out`, where to put the smoothed time. Each time is a count and the counts that make a second. With no timer (1 count
   a second), or the smoother off, the sound's time is passed through.
   Runs while a movie with sound plays, each time the movie asks the sound for its time (sfadxt_GetTimeTst); the player
   sees the pictures keep in step with the sound.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c SFTST_Calc
void SFTST_Calc(SfdTst *tst, SfdRatio *mt, SfdRatio *hlp, SfdRatio *out) {
    long adj;
    long est;
    long excess;
    long ave;
    long tol;
    long q;
    long step;
    long t;
    int d;

    if (hlp->den == 1 || tst->tstflg == 0) {
        *out = *mt;
        return;
    }
    /* Step 1. The sound's time never counts as going backwards. */
    mt->num = (tst->mt_max > mt->num) ? tst->mt_max : mt->num;
    /* Step 2. While paused, do not adjust. When the sound's time first moves on again, restart from it (plus the set
       starting allowance) and clear the list. */
    if (tst->pastat == 1) {
        tst->adjmode = 0;
    } else if (tst->adjmode == 0) {
        if (mt->num > tst->mt_max) {
            tst->adjmode = 1;
            if (tst->base_hlp == -1) {
                adj = mt->den * tst->adj_start / tst->adj_start_unit;
            } else {
                adj = mt->den * tst->adj_poff / tst->adj_poff_unit;
            }
            tst->base_hlp = hlp->num;
            tst->base_out = mt->num + adj;
            sftst_ResetHist(tst);
        } else if (tst->adjflg == 0) {
            tst->adjmode = 1;
        }
    }
    tst->mt_max = (tst->mt_max > mt->num) ? tst->mt_max : mt->num;
    /* Step 3. Estimate the time now: the base time plus what the timer has counted since the base. */
    if (tst->base_hlp != -1) {
        est = tst->base_out + mt->den * (hlp->num - tst->base_hlp) / hlp->den;
    } else {
        est = 0;
    }
    /* Step 4 (not adjusting). Never run ahead of the sound's time. */
    if (tst->adjmode == 0) {
        if (tst->mt_max < est) {
            if (tst->adjflg != 0) {
                tst->base_hlp = hlp->num;
                tst->base_out = tst->mt_max;
            } else {
                tst->base_hlp = hlp->num;
                tst->base_out = tst->out_time;
            }
            tst->adj_limit++;
        }
    /* Step 4 (adjusting). More than the big limit off: jump to the sound's time. Otherwise add the difference to the
       list and, when the average is past the small limit, move the base by a few half-limits towards the sound. */
    } else if (tst->adjflg == 1) {
        excess = mt->den * tst->excess / tst->excess_unit;
        if (excess < ((mt->num - est < 0) ? -(mt->num - est) : mt->num - est)) {
            tst->base_hlp = hlp->num;
            tst->base_out = mt->num;
            sftst_ResetHist(tst);
            tst->excesserr++;
        } else {
            ave = sftst_UpdateMovAve(tst, (int)(mt->num - est));
            tol = mt->den * tst->tolerance / tst->tolerance_unit;
            if (tol < ((ave < 0) ? -ave : ave)) {
                if (tol < ave) {
                    q = ave * 2 / tol - 1;
                    tst->adj_front += (int)q;
                } else {
                    q = ave * 2 / tol + 1;
                    tst->adj_rear -= (int)q;
                }
                step = q * tol / 2;
                tst->base_hlp = hlp->num;
                tst->base_out = est + step;
                sftst_ModifyHist(tst, (int)step);
            }
        }
    }
    /* Step 5. The answer is the corrected estimate, never earlier than the last answer. */
    if (tst->base_hlp != -1) {
        t = tst->base_out + mt->den * (hlp->num - tst->base_hlp) / hlp->den;
    } else {
        t = 0;
    }
    out->num = t;
    out->den = mt->den;
    if (out->num < tst->out_time) {
        out->num = tst->out_time;
        out->den = tst->out_unit;
    }
    /* Step 6. Keep the values and the largest and smallest differences seen, for developers. */
    tst->master_time = mt->num;
    tst->master_unit = mt->den;
    tst->help_time = hlp->num;
    tst->help_unit = hlp->den;
    tst->out_time = out->num;
    tst->out_unit = out->den;
    d = (int)(mt->num - out->num);
    if (tst->adjmode == 0) {
        tst->diff_l_max = (tst->diff_l_max > d) ? tst->diff_l_max : d;
        tst->diff_l_min = (tst->diff_l_min < d) ? tst->diff_l_min : d;
    } else {
        tst->diff_a_max = (tst->diff_a_max > d) ? tst->diff_a_max : d;
        tst->diff_a_min = (tst->diff_a_min < d) ? tst->diff_a_min : d;
    }
    sftst_last = tst;
    sftst_DebWrite(tst);
}

/* Adds one line of the smoother's values to the developers' record, starting again after the headings when less than
   1,024 bytes are left. Each line is the smoother's address, then the timer's time in seconds and in thousandths, then
   the times and the counts below, as numbers separated by commas (%08X writes a number as 8 hexadecimal digits, %d as
   an ordinary number). Without memory for the record it does nothing, which is always so in both games.
   Code note: the format text is put in a variable before the sums; written straight into sprintf the code comes out
   different.
   Runs while a movie plays (SFTST_Calc).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtst.c sftst_DebWrite
void sftst_DebWrite(SfdTst *tst) {
    char buf[256];
    int len;
    int sec;
    int ms;
    double d;
    char *fmt;

    if (sftst_debout_buf == 0) {
        return;
    }
    /* See the code note above. */
    fmt = "%08X, %d, %d, %08X%08X, %d, %d, %d, %d,   %d, %d,   %d, %d, %d, %d,   %d, %d,   %d, %d, %d, %d, %d,   "
          "%d, %d,   %d \n";
    sec = tst->help_time / tst->help_unit;
    d = (double)tst->help_time / (double)tst->help_unit * 1000.0 + 0.5;
    ms = (int)d;
    if ((double)ms > d) {
        ms--;
    }
    len = sprintf(buf, fmt, tst, sec, ms, (int)(tst->help_time >> 32), (int)tst->help_time,
                  (int)(tst->help_time & 0x7FFFFFFF), (int)tst->mt_max, (int)tst->master_time, (int)tst->out_time,
                  (int)(tst->master_time - tst->out_time), (int)(tst->mt_max - tst->out_time), tst->diff_l_max,
                  tst->diff_l_min, tst->diff_a_max, tst->diff_a_min, tst->pastat, tst->adjmode, tst->resethist,
                  tst->excesserr, tst->adj_limit, tst->adj_front, tst->adj_rear, tst->movave_1st, tst->movave_2nd,
                  sfadxt_stat);
    strcpy(sftst_debout_write, buf);
    sftst_debout_write += len;
    if (sftst_debout_write >= sftst_debout_buf + sftst_debout_siz - 1024) {
        sftst_debout_write = sftst_debout_round;
    }
}
