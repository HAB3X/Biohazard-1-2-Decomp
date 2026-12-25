// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXPS2_Lock.c */
/* CRI ADX on the PS2: entering the critical section.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Takes the sound library's lock: a marker only one job can hold at a time (see libraries/README.md). While a job
   holds it, no other job changes the sound and file records, so none of them is ever seen half-changed.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXPS2_Lock
void ADXPS2_Lock(void) {
    SVM_Lock();
}
