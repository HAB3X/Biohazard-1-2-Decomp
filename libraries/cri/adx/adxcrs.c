// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxcrs.c */
/* CRI ADXCRS: the critical section of the ADX libraries.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxcrs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define adxcrs_lock_cnt adxcrs_lvl
#endif
#include "cri/adxcrs.h"
#include "cri/svm.h"

extern int adxcrs_lock_cnt;

/* Starts the sound library's lock (see ADXCRS_Lock): clears its count of how many times over it is held.
   ADXT_Init calls it when the sound library starts, at start-up.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Init
void ADXCRS_Init(void) {
    adxcrs_lock_cnt = 0;
}

/* Takes the sound library's lock: a marker only one job can hold at a time (see libraries/README.md). While a job
   holds it, no other job changes the sound records, so none of them is ever seen half-changed.
   The sound player's parts take it around each change to their shared records (27 places, among them ADXT_ExecServer,
   the sound player's regular round, and ADXT_StartSj).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Lock
void ADXCRS_Lock(void) {
    SVM_Lock();
}

/* Gives the sound library's lock (see ADXCRS_Lock) back, so the other jobs can carry on.
   Each place that takes the lock gives it back with this.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Unlock
void ADXCRS_Unlock(void) {
    SVM_Unlock();
}
