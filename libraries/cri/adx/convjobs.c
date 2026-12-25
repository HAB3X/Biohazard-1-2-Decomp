// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > convjobs.c */
/* CRI ADXPD: the jobs that decode blocks of ADX samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/convjobs.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; the decoder (unpacker) turns packed sound data back into sound values; a scrambled sound needs its key
   text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxpd.h"
#include "cri/string_2.h"
#include "cri/adxdcd.h"

extern int adxpd_odd_block_error;
AdxPdObj adxpd_obj[ADXPD_MAX_OBJ] = {0};

/* Starts the expanding workers (ADXPD: the parts that turn blocks of packed ADX data into sound values, one worker for
   each sound being unpacked): it clears all 16 workers' records, so all are free. The unpacker's start-up calls it
   (ADXB_Init).
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_xpnd_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_Init
void ADXPD_Init(void) {
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}

/* Shuts down the expanding workers: it clears all 16 workers' records. The unpacker's shut-down calls it (ADXB_Finish).
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_xpnd_1_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_Finish
void ADXPD_Finish(void) {
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}

/* Makes an expanding worker: the part that turns blocks of ADX data into plain sound values. It starts set for a sound
   of 44,100 values a second with a cutoff frequency of 500 cycles a second; from those two numbers it works out its two
   guess weights (ADX stores each value as a small change from a guess made from the two values before, and the weights
   say how much each of those counts). The sound's own header later sets the real numbers (ADXPD_SetCoef). Out: the
   worker, or 0 when all 16 are in use. The unpacker calls it when it is made (ADXB_Create).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_Create
AdxPdObj *ADXPD_Create(void) {
    AdxPdObj *pd;
    int i;
    for (i = 0; i < ADXPD_MAX_OBJ; i++) {
        if (adxpd_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXPD_MAX_OBJ) {
        return 0;
    }
    pd = &adxpd_obj[i];
    memset(pd, 0, sizeof(AdxPdObj));
    pd->used = 1;
    pd->id = i;
    pd->mode = 0;
    pd->stat = ADXPD_STAT_STOP;
    ADX_GetCoefficient(500, 44100, &pd->k0, &pd->k1);
    memset(pd->dly, 0, sizeof(pd->dly));
    return pd;
}

/* Works out an expanding worker's two guess weights (see ADXPD_Create) from the sound's rate (`sfreq`, sound values a
   second) and its cutoff frequency (`cutoff`, cycles a second), both from the sound's header. The unpacker calls it
   when it reads an ADX header (ADXB_DecodeHeaderAdx).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_SetCoef
void ADXPD_SetCoef(AdxPdObj *pd, int sfreq, int cutoff) {
    ADX_GetCoefficient(cutoff, sfreq, &pd->k0, &pd->k1);
}

/* Sets the two carried-over sound values of both channels: the last two values unpacked, which the next guesses start
   from. The unpacker sets them when it reads a header, and puts saved ones back when a loop restarts
   (ADXB_RestoreSnapshot).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_SetDly
void ADXPD_SetDly(AdxPdObj *pd, unsigned short *dly1, unsigned short *dly2) {
    pd->dly[0][0] = dly1[0];
    pd->dly[0][1] = dly2[0];
    pd->dly[1][0] = dly1[1];
    pd->dly[1][1] = dly2[1];
}

/* Gives the two carried-over sound values of both channels (see ADXPD_SetDly). The unpacker saves them at a loop's
   start (ADXB_TakeSnapshot).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_GetDly
void ADXPD_GetDly(AdxPdObj *pd, unsigned short *dly1, unsigned short *dly2) {
    dly1[0] = pd->dly[0][0];
    dly2[0] = pd->dly[0][1];
    dly1[1] = pd->dly[1][0];
    dly2[1] = pd->dly[1][1];
}

/* Sets the key for scrambled ADX data: the key number `seed`, and `mul` and `add`, the two numbers that make each next
   key number from the one before (times `mul`, plus `add`). The unpacker sets it when it reads a header, and puts a
   saved one back when a loop restarts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_SetExtPrm
void ADXPD_SetExtPrm(AdxPdObj *pd, short seed, short mul, short add) {
    pd->seed = seed;
    pd->mul = mul;
    pd->add = add;
}

/* Gives the key for scrambled ADX data (see ADXPD_SetExtPrm), with the key number as it is now, after the blocks
   unpacked so far have each moved it on. The unpacker saves it at a loop's start (ADXB_TakeSnapshot).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_GetExtPrm
void ADXPD_GetExtPrm(AdxPdObj *pd, unsigned short *seed, unsigned short *mul, unsigned short *add) {
    *seed = pd->seed;
    *mul = pd->mul;
    *add = pd->add;
}

/* Frees an expanding worker. The unpacker calls it when it is freed (ADXB_Destroy).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_Destroy
void ADXPD_Destroy(AdxPdObj *pd) {
    if (pd != 0) {
        pd->used = 0;
        memset(pd, 0, sizeof(AdxPdObj));
    }
}

/* Sets an expanding worker's mode number. Nothing in this file reads it, so what it changes is not known. No code in
   either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_SetMode
void ADXPD_SetMode(AdxPdObj *pd, int mode) {
    pd->mode = mode;
}

/* Gives an expanding worker's state: idle, waiting to run, running or finished. The unpacker asks it at each of its
   passes (ADXB_ExecOneAdx and the WAV, AIFF and AU ones).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_GetStat
int ADXPD_GetStat(AdxPdObj *pd) {
    return pd->stat;
}

/* Gives an idle expanding worker blocks of two-channel data (`ibuf`, `nblk`: the data and how many ADX blocks of 18
   bytes) and the two areas of sound memory to expand the left and right channels into. Out: 1 when taken, 0 when the
   worker is busy. The unpacker calls it for stereo sound (ADXB_EvokeExpandSte).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_EntrySte
int ADXPD_EntrySte(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obufl, short *obufr) {
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->obufr = obufr;
        pd->ibuf = ibuf;
        pd->nblk = nblk;
        pd->obufl = obufl;
        pd->channels = ADXPD_CH_STEREO;
        return 1;
    }
    return 0;
}

/* Sets an idle expanding worker to run at its next pass. The unpacker calls it after it has given the worker its data.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_Start
void ADXPD_Start(AdxPdObj *pd) {
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->nblk_decoded = 0;
        pd->stat = ADXPD_STAT_DECODE_QUEUED;
    }
}

/* Stops an expanding worker and clears its carried-over sound values. The unpacker calls it when a sound stops
   (ADXB_Stop).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_Stop
void ADXPD_Stop(AdxPdObj *pd) {
    pd->stat = ADXPD_STAT_STOP;
    memset(pd->dly, 0, sizeof(pd->dly));
}

/* Makes a finished expanding worker idle again, ready for new data. The unpacker calls it after each pass.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_Reset
void ADXPD_Reset(AdxPdObj *pd) {
    if (pd->stat == ADXPD_STAT_DECEND) {
        pd->stat = ADXPD_STAT_STOP;
    }
}

/* Gives how many blocks an expanding worker expanded in its last run. ADXB_EndDecode asks it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_GetNumBlk
int ADXPD_GetNumBlk(AdxPdObj *pd) {
    return pd->nblk_decoded;
}

/* Notes that a two-channel run expanded an odd number of blocks: left and right come in pairs of blocks, so an odd
   count leaves one channel a block ahead. A mark for developers; nothing in the game reads it. ADXPD_ExecHndl calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c adxpd_error
void adxpd_error(void) {
    adxpd_odd_block_error = 1;
}

/* Does an expanding worker's work: expands all the blocks it was given in one go, one channel or two, checks that a
   two-channel run gave an even number of blocks (adxpd_error if not), and marks itself finished. The unpacker runs it
   at each pass of its work (ADXB_ExecOneAdx).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_ExecHndl
void ADXPD_ExecHndl(AdxPdObj *pd) {
    if (pd->stat == ADXPD_STAT_DECODE_QUEUED) {
        pd->stat = ADXPD_STAT_DECODING;
    }
    if (pd->stat != ADXPD_STAT_DECODING) {
        return;
    }
    if (pd->channels == ADXPD_CH_MONO) {
        pd->nblk_decoded = ADX_DecodeMono4(pd->ibuf, pd->nblk, pd->obufl, pd->dly[0], pd->k0,
                                           pd->k1, &pd->seed, pd->mul, pd->add);
    } else {
        pd->nblk_decoded = ADX_DecodeSte4(pd->ibuf, pd->nblk, pd->obufl, pd->dly[0], pd->obufr,
                                          pd->dly[1], pd->k0, pd->k1, &pd->seed, pd->mul, pd->add);
        if (pd->nblk_decoded % 2 == 1) {
            adxpd_error();
        }
    }
    pd->stat = ADXPD_STAT_DECEND;
}

/* Does one pass of work for every expanding worker in use. No code in either game calls it: each unpacker runs its own
   worker.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/convjobs.c ADXPD_ExecServer
void ADXPD_ExecServer(void) {
    int i;
    for (i = 0; i < ADXPD_MAX_OBJ; i++) {
        if (adxpd_obj[i].used == 1) {
            ADXPD_ExecHndl(&adxpd_obj[i]);
        }
    }
}
