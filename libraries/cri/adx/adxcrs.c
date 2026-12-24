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

/* Starts the sound library's lock: clears its count.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Init
void ADXCRS_Init(void) {
    adxcrs_lock_cnt = 0;
}

/* Takes the sound library's lock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Lock
void ADXCRS_Lock(void) {
    SVM_Lock();
}

/* Gives the sound library's lock back.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxcrs.c ADXCRS_Unlock
void ADXCRS_Unlock(void) {
    SVM_Unlock();
}
