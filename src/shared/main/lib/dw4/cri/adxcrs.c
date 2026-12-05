// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxcrs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#ifdef VERSION_F2   /* File 2's names for these */
#define adxcrs_lock_cnt adxcrs_lvl
#endif
#include "dw4/cri/svm.h"
#include "dw4/cri/adxcrs.h"

extern int adxcrs_lock_cnt;


// src: DW4 src/cri/adxcrs.c ADXCRS_Init
void ADXCRS_Init(void) {
    adxcrs_lock_cnt = 0;
}


// src: DW4 src/cri/adxcrs.c ADXCRS_Lock
void ADXCRS_Lock(void) {
    SVM_Lock();
}


// src: DW4 src/cri/adxcrs.c ADXCRS_Unlock
void ADXCRS_Unlock(void) {
    SVM_Unlock();
}
