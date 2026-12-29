// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_scan2.c */
/* CRI ADX encoder (ADXSJE): packing a block of 4-bit samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; the sound player (ADXT) plays one sound from its
   start to its end.
   The words these comments use are explained in libraries/README.md. */
#ifndef VERSION_F2    /* File 2 lists pflt_get_rsig itself */
#define pflt_get_rsig func_0012E290
#endif
#include "cri/adxenc.h"

short pflt_get_rsig(PredictFilt *f, int i);

/* Lays one channel's packed block out as bytes. For each sound value: scale its difference to full range, cut it
   down to 4 bits (rounded, from -8 to 7), note what the sound player will
   rebuild from it (the 4 bits times the scale, brought to full range again), and pack the 4 bits into the output
   bytes, two values to a byte.
   adxsje_encode_blk calls it for each channel of each block.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c adxsje_set_rsig
void adxsje_set_rsig(AdxEnc *e, int ch) {
    int j = 0;
    PredictFilt *f;
    short *resid;
    short *norm;
    short *recon;
    unsigned char *data;
    int per;
    int byte;
    int level;
    int i;
    int nib;

    resid = e->rsig[ch];
    norm = e->rsig_g[ch];
    recon = e->rsig_q[ch];
    data = (unsigned char *)e->sdata[ch];
    per = 8 / e->bps;
    f = e->pflt[ch];
    byte = -1;
    for (i = 0; i < e->nsmpl_blk; i++) {
        resid[i] = pflt_get_rsig(f, i);
        level = resid[i] * f->dgain;
        level = (level > 32767) ? 32767 : ((level < -32768) ? -32768 : level);
        norm[i] = level;
        if (norm[i] < 0) {
            level = (level - 2340) / 4681;
        } else {
            level = (level + 2340) / 4681;
        }
        nib = level >= 7 ? 7 : (level < -8 ? -8 : level);
        level = nib * f->gain * f->dgain;
        level = (level > 32767) ? 32767 : ((level < -32768) ? -32768 : level);
        recon[i] = level;
        if (i % per == 0) {
            byte++;
            data[byte] = 0;
            j = 1;
        }
        nib = ((nib << (8 - e->bps)) & 0xff) >> (8 - e->bps);
        data[byte] |= nib << ((per - j) * e->bps);
        j++;
    }
}
