// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adx_rnaa.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md. */
#include "cri/adxrna.h"

// ADXRNA_ClearBuf: empty in the released game (it only returns).

/* Does nothing in the released game. No function in the game calls it by name.
   Name: CRI's, from Monster Hunter's symbol list. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED80 (the same bytes as this function, under the donor's name)
void ADXRNA_ClearBuf(void) {
}

/* Gives the sound output's sampling rate (sound values a second). No code in either game calls it.
   Name: CRI's, from Monster Hunter's symbol list. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDA4 (the same bytes as this function, under the donor's name)
int ADXRNA_GetSfreq(Ps2Rna *rna) {
    return PS2RNA_GetSfreq(rna);
}

/* Gives the sound output's volume. No code in either game calls it.
   Name: CRI's, from Monster Hunter's symbol list. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDC4 (the same bytes as this function, under the donor's name)
int ADXRNA_GetOutVol(Ps2Rna *rna) {
    return PS2RNA_GetOutVol(rna);
}

/* Gives the left-right position of one channel of the sound output. No code in either game calls it.
   Name: CRI's, from Monster Hunter's symbol list. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDE4 (the same bytes as this function, under the donor's name)
int ADXRNA_GetOutPan(Ps2Rna *rna, int ch) {
    return PS2RNA_GetOutPan(rna, ch);
}
