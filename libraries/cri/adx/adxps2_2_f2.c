// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxps2_2_f2.c */
/* CRI ADX on the PS2: the functions the game can have called from the CRI threads.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/svm.h"

/* Registers a function of the game's to run on the screen-refresh round.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrVsync
void ADXM_SetCbUsrVsync(SvmSvrFunc func, void *object) {
    SVM_SetCbSvrId(1, 0, func, object);
}

/* Registers a function of the game's to run on the idle round.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxps2.c ADXM_SetCbUsrIdle
void ADXM_SetCbUsrIdle(SvmSvrFunc func, void *object) {
    SVM_SetCbSvrId(7, 0, func, object);
}
