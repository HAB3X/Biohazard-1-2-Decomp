// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXRNA_GetOutBalance.c */
/* CRI ADX sound output: the balance and the bits per sample.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define ADXRNA_GetOutBalance func_0012C5D0
#include "cri/adxrna.h"

/* Gives a sound output's left-right balance, which is always 0: this console's output has none.
   The source tag below names ADXT_GetDrctLvl, a different function whose code (return 0) is the same as this one's;
   Digimon World 4's own ADXRNA_GetOutBalance asks PS2RNA_GetOutBalance instead.
   ADXT_SetOutBalance asks it after it sets a balance, so a sound player always records 0.
   Name: worked out from its place: in CRI's file (Digimon World 4's decomp, src/cri/adxrna.c) ADXRNA_GetOutBalance
   comes just before ADXRNA_GetBitPerSmpl, as here. The symbol lists have no name for it yet.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl (the same bytes as this function, under the donor's name)
int ADXRNA_GetOutBalance(Ps2Rna *rna) {
    return 0;
}

/* Gives how many bits each sound value has in the sound output, as PS2RNA_GetBitPerSmpl reports it.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxrna.c ADXRNA_GetBitPerSmpl
int ADXRNA_GetBitPerSmpl(void) {
    return PS2RNA_GetBitPerSmpl();
}
