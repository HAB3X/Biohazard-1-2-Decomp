// cc: ee-gcc2.96 -O2 -g2
/* BOTH GAMES | libraries > cri > adx > ADXPD_EntryMono.c */
/* CRI ADX expander: giving it mono data.
   From a matched decomp.me scratch (decomp.me/scratch/w9tY9).
   Words used here: a channel is one track of a sound, such as the left or the right.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxpd.h"

/* Gives an idle expanding worker blocks of one-channel data and the area to expand them into. Out: 1 when taken, 0 when
   the worker is busy. ADXB_EvokeExpandMono calls it for one-channel sound.
   Name: from Auto Modellista's symbol table (another Capcom game; CRI's own name). */
// src: DECOMPME w9tY9.c ADXPD_EntryMono
int ADXPD_EntryMono(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obufl) {
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->channels = ADXPD_CH_MONO;
        pd->ibuf = ibuf;
        pd->nblk = nblk;
        pd->obufl = obufl;
        pd->obufr = 0;
        return 1;
    }

    return 0;
}
