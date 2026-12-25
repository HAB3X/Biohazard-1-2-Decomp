// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_Unlock.c */
/* CRI ADX on the PS2: leaving the critical section.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Gives the sound library's lock (see ADXM_Lock) back, so the other jobs can carry on.
   Each place that takes ADXM_Lock gives it back with this (flFileLength, get_file_length, flFileAppend,
   adxm_unlock_counted, SFLIB_UnlockCs).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_Unlock
void ADXM_Unlock(void) {
    SVM_Unlock();
}
