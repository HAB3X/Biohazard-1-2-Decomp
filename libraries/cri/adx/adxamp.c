// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxamp.c */
/* CRI ADXAMP: the peak level of each channel of decoded sound, one record per frame.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxamp.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a pipe is CRI's queue of data (SJ) between two parts
   of the library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxamp.h"
#include "cri/adxcrs.h"
#include "cri/string_2.h"

#define ADXAMP_MAX_OBJ 16
#define ADXAMP_MAX_CH 2

enum AdxAmpStat {
    ADXAMP_STAT_STOP = 0,
    ADXAMP_STAT_EXEC = 2
};

struct AdxAmpObj {
    signed char used;               /* 0x00 */
    signed char stat;               /* 0x01: ADXAMP_STAT_* */
    signed char maxnch;             /* 0x02 */
    char rsrv;                      /* 0x03 */
    SfdSj *sji[ADXAMP_MAX_CH];      /* 0x04: decoded samples in */
    SfdSj *sjo[ADXAMP_MAX_CH];      /* 0x0c: amplitude records out */
    int nsmpl[ADXAMP_MAX_CH];       /* 0x14: samples measured, per channel */
    int nch;                        /* 0x1c */
    int sfreq;                      /* 0x20 */
    float frmlen;                   /* 0x24: seconds per measured frame */
    float frmprd;                   /* 0x28 */
    int nfrm;                       /* 0x2c: frames measured */
};

int adxamp_init_cnt = 0;
AdxAmpObj adxamp_obj[ADXAMP_MAX_OBJ] = {0};

void adxamp_extract(AdxAmpObj *amp);

/* Starts the loudness meters. (A loudness meter watches a sound as it plays and reports its peaks; a game can use it
   to drive a volume display or a character's mouth.) The first caller clears the records; later callers are only
   counted.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_Init
void ADXAMP_Init(void) {
    if (adxamp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
    adxamp_init_cnt++;
}

/* Counts one user of the loudness meters out; the last one clears the records.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_Finish
void ADXAMP_Finish(void) {
    if (--adxamp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
}

/* Makes a loudness meter. In: `maxnch`, how many channels; `sji`, the pipes the sound comes from, one for each channel;
   `sjo`, the pipes its readings go to. Out: the meter, stopped, measuring in tenths of a second, or 0 when all 16 are
   in use. It starts set for 44,100 sound values a second (the sound's own rate is set later, ADXAMP_SetSfreq). The
   pipes are CRI's data queues (see the file top). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_Create
AdxAmpObj *ADXAMP_Create(int maxnch, SfdSj **sji, SfdSj **sjo) {
    AdxAmpObj *amp;
    int i;
    int ch;

    for (i = 0; i < ADXAMP_MAX_OBJ; i++) {
        if (adxamp_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXAMP_MAX_OBJ) {
        return 0;
    }
    ADXCRS_Lock();
    amp = &adxamp_obj[i];
    amp->maxnch = maxnch;
    for (ch = 0; ch < maxnch; ch++) {
        amp->nsmpl[ch] = 0;
        amp->sji[ch] = sji[ch];
        amp->sjo[ch] = sjo[ch];
    }
    amp->sfreq = 44100;
    amp->stat = ADXAMP_STAT_STOP;
    amp->nfrm = 0;
    amp->frmlen = 0.1f;
    amp->nch = maxnch;
    amp->frmprd = 0.1f;
    amp->used = 1;
    ADXCRS_Unlock();
    return amp;
}

/* Gives a loudness meter's record back. The record is the meter's notes (its pipes, counts and settings); it is cleared
   so the meter is free again. The sound player calls it when it frees a player (ADXT_Destroy).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_Destroy
void ADXAMP_Destroy(AdxAmpObj *amp) {
    if (amp != 0) {
        ADXCRS_Lock();
        memset(amp, 0, sizeof(AdxAmpObj));
        ADXCRS_Unlock();
    }
}

/* Gives a loudness meter's state: stopped or measuring.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_GetStat
int ADXAMP_GetStat(AdxAmpObj *amp) {
    return amp->stat;
}

/* Starts a loudness meter measuring: zeroes its counts, and empties and clears every input and output pipe.
   The sound player calls it when a sound starts (adxt_start_sj).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_Start
void ADXAMP_Start(AdxAmpObj *amp) {
    SfdSjChunk ck;
    SfdSj *sj;
    int ch;

    for (ch = 0; ch < amp->maxnch; ch++) {
        amp->nsmpl[ch] = 0;
    }
    amp->nfrm = 0;
    for (ch = 0; ch < amp->maxnch; ch++) {
        sj = amp->sji[ch];
        sj->vtbl->reset(sj);
        sj->vtbl->getChunk(sj, SJ_LIN_FREE, sj->vtbl->getNumData(sj, SJ_LIN_FREE), &ck);
        memset(ck.data, 0, ck.len);
        sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &ck);
    }
    for (ch = 0; ch < amp->maxnch; ch++) {
        sj = amp->sjo[ch];
        sj->vtbl->reset(sj);
        sj->vtbl->getChunk(sj, SJ_LIN_FREE, sj->vtbl->getNumData(sj, SJ_LIN_FREE), &ck);
        memset(ck.data, 0, ck.len);
        sj->vtbl->ungetChunk(sj, SJ_LIN_FREE, &ck);
    }
    amp->stat = ADXAMP_STAT_EXEC;
}

/* Stops a loudness meter.
   The sound player calls it when a sound stops (ADXT_StopWithoutLsc).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_Stop
void ADXAMP_Stop(AdxAmpObj *amp) {
    amp->stat = ADXAMP_STAT_STOP;
}

/* Does one round of work for a loudness meter, if it is measuring.
   ADXAMP_ExecServer runs it for every meter in use.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_ExecHndl
void ADXAMP_ExecHndl(AdxAmpObj *amp) {
    if (amp->stat == ADXAMP_STAT_EXEC) {
        adxamp_extract(amp);
    }
}

/* Does one round of work for every loudness meter in use.
   No code in either game calls it, so the meters never measure in Outbreak.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_ExecServer
void ADXAMP_ExecServer(void) {
    AdxAmpObj *amp;
    int i;

    for (i = 0, amp = adxamp_obj; i < ADXAMP_MAX_OBJ; i++, amp++) {
        if (amp->used == 1) {
            ADXAMP_ExecHndl(amp);
        }
    }
}

/* Gives how many sound values of the first channel a loudness meter has measured.
   Every channel moves on together, so the first channel's count stands for all. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_GetExtractNumSmpl
int ADXAMP_GetExtractNumSmpl(AdxAmpObj *amp) {
    return amp->nsmpl[0];
}

/* Sets the sampling rate a loudness meter counts its time slices by. A time slice is a stretch of sound the meter gives
   one reading for (0.1 seconds unless set). The sound player sets the rate from the sound's header (adxt_stat_decinfo).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_SetSfreq
void ADXAMP_SetSfreq(AdxAmpObj *amp, int sfreq) {
    amp->sfreq = sfreq;
}

/* Gives the sampling rate a loudness meter counts its time slices by.
   (A time slice: the stretch of sound the meter gives one reading for.) No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_GetSfreq
int ADXAMP_GetSfreq(AdxAmpObj *amp) {
    return amp->sfreq;
}

/* Sets how long each of a loudness meter's time slices is, in seconds.
   No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c ADXAMP_SetFrmLen
void ADXAMP_SetFrmLen(AdxAmpObj *amp, float frmlen) {
    amp->frmlen = frmlen;
}

/* Does a loudness meter's measuring: for each channel and each whole time slice of sound waiting, finds the loudest
   sound value in the slice and writes a 16-byte reading (the peak, the running count of values, the sampling rate
   and the slice's length) to the output pipe. The sound itself is handed on as used.
   ADXAMP_ExecHndl runs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxamp.c adxamp_extract
void adxamp_extract(AdxAmpObj *amp) {
    SfdSjChunk ck;
    SfdSjChunk rec;
    short *sample;
    int *out;
    int ch;
    int frm;
    int navail;
    int nroom;
    int n;
    int got;
    int count;
    int peak;
    int value;
    int i;
    int k;

    /* Step 1. Work out how many sound values make a slice. */
    frm = (int)(amp->sfreq * amp->frmlen);
    for (ch = 0; ch < amp->nch; ch++) {
        /* Step 2. For each channel: how many whole slices are waiting, and how many readings there is room for. */
        navail = amp->sji[ch]->vtbl->getNumData(amp->sji[ch], SJ_LIN_DATA) / 2 / frm;
        nroom = amp->sjo[ch]->vtbl->getNumData(amp->sjo[ch], SJ_LIN_FREE) / 16;
        n = navail < nroom ? navail : nroom;
        for (i = 0; i < n; i++) {
            peak = 0;
            /* Step 3. For one slice: take the sound in whatever pieces the pipe gives and keep the largest value,
               sign aside. */
            for (got = 0; got < frm; got += count) {
                amp->sji[ch]->vtbl->getChunk(amp->sji[ch], SJ_LIN_DATA, (frm - got) * 2, &ck);
                count = ck.len / 2;
                for (sample = (short *)ck.data, k = 0; k < count; k++, sample++) {
                    value = *sample;
                    if (value < 0) {
                        value = -value;
                    }
                    if (peak < value) {
                        peak = value;
                    }
                }
                amp->sji[ch]->vtbl->putChunk(amp->sji[ch], SJ_LIN_FREE, &ck);
            }
            /* Step 4. Write the reading and count the slice. */
            amp->sjo[ch]->vtbl->getChunk(amp->sjo[ch], SJ_LIN_FREE, 16, &rec);
            /* No room in the output for the reading: the program stops here for ever. */
            if (rec.len == 0) {
                for (;;) {
                }
            }
            out = (int *)rec.data;
            out[0] = peak;
            out[1] = amp->nsmpl[ch];
            out[2] = amp->sfreq;
            out[3] = frm;
            amp->sjo[ch]->vtbl->putChunk(amp->sjo[ch], SJ_LIN_DATA, &rec);
            amp->nsmpl[ch] += frm;
            amp->nfrm++;
        }
    }
}
