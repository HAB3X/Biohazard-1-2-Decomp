// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtst.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

extern int sftst_debout_siz;

extern char *sftst_debout_buf;

void sftst_ResetHist(SfdTst *tst);

int sftst_UpdateMovAve(SfdTst *tst, int value);

void sftst_ModifyHist(SfdTst *tst, int delta);

int sftst_CalcMovAve(SfdTst *tst);

void sftst_DebInit(void);

// src: DW4 src/cri/sfdtst.c SFTST_Create
void SFTST_Create(SfdTst *p)  {
    memset(p, 0, 0x1C0);
    p->tstflg = 1;
    p->pastat = 0;
    p->adjmode = 0;
    p->paused = 1;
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

// src: DW4 src/cri/sfdtst.c sftst_ResetHist
void sftst_ResetHist(SfdTst *tst)  {
    memset(tst->values, 0, 0xF0);
    tst->pos = 0;
    tst->resethist = tst->resethist + 1;
}

/* Returns the first copied value so it holds v0 and the second takes v1. */
// src: DW4 src/cri/sfdtst.c SFTST_SetTolerance
long SFTST_SetTolerance(SfdTst *tst, SfdRatio *ratio)  {
    long r = ratio->num;
    tst->tolerance = r;
    tst->tolerance_unit = ratio->den;
    return r;
}

// src: DW4 src/cri/sfdtst.c SFTST_SetExcessErr
void SFTST_SetExcessErr(SfdTst *tst, SfdRatio *ratio)  {
    tst->excess = ratio->num;
    tst->excess_unit = ratio->den;
}

// src: DW4 src/cri/sfdtst.c SFTST_SetAdjStart
void SFTST_SetAdjStart(SfdTst *tst, SfdRatio *ratio)  {
    tst->adj_start = ratio->num;
    tst->adj_start_unit = ratio->den;
}

// src: DW4 src/cri/sfdtst.c SFTST_SetAdjPoff
long SFTST_SetAdjPoff(SfdTst *tst, SfdRatio *ratio)  {
    long a;
    long b;
    a = ratio->num;
    tst->adj_poff = a;
    b = ratio->den;
    tst->adj_poff_unit = b;
    return a;
}

// src: DW4 src/cri/sfdtst.c SFTST_SetMovaveRange
void SFTST_SetMovaveRange(SfdTst *tst, int count)  {
    if (count > 0) {
        tst->count = count;
    }
}

// src: DW4 src/cri/sfdtst.c SFTST_Pause
void SFTST_Pause(SfdTst *tst, unsigned int pastat)  {
    tst->pastat = pastat;
}

// src: DW4 src/cri/sfdtst.c SFTST_SetAdjFlg
void SFTST_SetAdjFlg(SfdTst *tst, int paused)  {
    tst->paused = paused;
}

// src: DW4 src/cri/sfdtst.c sftst_UpdateMovAve
int sftst_UpdateMovAve(SfdTst *tst, int value)  {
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

// src: DW4 src/cri/sfdtst.c sftst_ModifyHist
void sftst_ModifyHist(SfdTst *tst, int delta)  {
    int i;
    for (i = 0; i < tst->count; i++) {
        tst->values[i] -= delta;
    }
    tst->movave_2nd = sftst_CalcMovAve(tst);
}

// src: DW4 src/cri/sfdtst.c sftst_CalcMovAve
int sftst_CalcMovAve(SfdTst *tst)  {
    int count = tst->count;
    int sum = 0;
    int i;
    for (i = 0; i < count; i++) {
        sum += tst->values[i];
    }
    return sum / count;
}

// src: DW4 src/cri/sfdtst.c SFDEB_InitTst
void SFDEB_InitTst(char *buf, int size)  {
    sftst_debout_buf = buf;
    sftst_debout_siz = size;
}

extern char *sftst_debout_buf;
extern int sftst_debout_siz;
extern char *sftst_debout_write;
extern char *sftst_debout_round;

/* The CSV column header the debug output begins with. */
typedef struct SftstColumns {
    char s[0x112];
} SftstColumns;
extern SftstColumns D_002227E0;

/* Empties the debug output buffer and writes the column header; later rows wrap round to after it. */
// src: DW4 src/cri/sfdtst.c sftst_DebInit
void sftst_DebInit(void)  {
    SftstColumns columns = D_002227E0;

    if (sftst_debout_buf != 0) {
        memset(sftst_debout_buf, 0, sftst_debout_siz);
        sftst_debout_write = sftst_debout_buf;
        strcpy(sftst_debout_write, columns.s);
        sftst_debout_write += strlen(columns.s);
        sftst_debout_round = sftst_debout_write;
    }
}

void sftst_DebInit(void);

extern SfdTst *sftst_last;
void sftst_DebWrite(SfdTst *tst);
void sftst_DebWrite(SfdTst *tst);

// src: DW4 src/cri/sfdtst.c SFTST_Calc
/* Stabilises the output time against the master time: tracks the master's maximum, and once adjusting
 * keeps a moving average of their difference, nudging the output base when it leaves the tolerance. */
void SFTST_Calc(SfdTst *tst, SfdRatio *mt, SfdRatio *hlp, SfdRatio *out)
{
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
    mt->num = (tst->mt_max > mt->num) ? tst->mt_max : mt->num;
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
        } else if (tst->paused == 0) {
            tst->adjmode = 1;
        }
    }
    tst->mt_max = (tst->mt_max > mt->num) ? tst->mt_max : mt->num;
    if (tst->base_hlp != -1) {
        est = tst->base_out + mt->den * (hlp->num - tst->base_hlp) / hlp->den;
    } else {
        est = 0;
    }
    if (tst->adjmode == 0) {
        if (tst->mt_max < est) {
            if (tst->paused != 0) {
                tst->base_hlp = hlp->num;
                tst->base_out = tst->mt_max;
            } else {
                tst->base_hlp = hlp->num;
                tst->base_out = tst->out_time;
            }
            tst->adj_limit++;
        }
    } else if (tst->paused == 1) {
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
