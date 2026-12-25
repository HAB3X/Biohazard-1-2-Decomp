// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxps2_0_ADXM_Lock.c */
/* CRI ADX on the PS2: entering the critical section.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

/* Takes the sound library's lock: a marker only one job can hold at a time (see libraries/README.md). While a job
   holds it, no other job changes the sound and file records, so none of them is ever seen half-changed.
   The game takes it while it asks the disc for a file's size or adds to a file (flFileLength, get_file_length,
   flFileAppend), and in its sound-bank code (adxm_lock_counted); the movie library takes it too (SFLIB_LockCs).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_Lock
void ADXM_Lock(void) {
    SVM_Lock();
}
