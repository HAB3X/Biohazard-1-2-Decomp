// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxps2_2_f2.c */
/* CRI ADX on the PS2: the functions the game can have called from the CRI threads.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/svm.h"

/* Stores a function of the game's to run on the screen-refresh round.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrVsync
void ADXM_SetCbUsrVsync(SvmSvrFunc func, void *object) {
    SVM_SetCbSvrId(1, 0, func, object);
}

/* Stores a function of the game's to run on the idle round.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrIdle
void ADXM_SetCbUsrIdle(SvmSvrFunc func, void *object) {
    SVM_SetCbSvrId(7, 0, func, object);
}
