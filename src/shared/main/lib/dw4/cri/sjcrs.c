// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjcrs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#ifdef VERSION_F2   /* File 2's names for these */
#define sjcrs_svr_cnt rna_crs_lvl
#endif
#include "dw4/cri/svm.h"
#include "dw4/cri/sj.h"

extern int sjcrs_svr_cnt;

extern int sjcrs_word;

void SJCRS_Init(void);


// src: DW4 src/cri/sjcrs.c SJCRS_Finish
void SJCRS_Finish(void) {
    sjcrs_svr_cnt = 0;
}


// src: DW4 src/cri/sjcrs.c SJCRS_BeginSvr
void SJCRS_BeginSvr(void) {
    sjcrs_svr_cnt++;
}


// src: DW4 src/cri/sjcrs.c SJCRS_EndSvr
void SJCRS_EndSvr(void) {
    sjcrs_svr_cnt--;
}


/* Clears the word after the server count; nothing in the executable calls it. Retail leaves the word's
 * address in v0 and stores through it, the code of a function that returns that address. */
// src: DW4 src/cri/sjcrs.c SJCRS_ClearWord
int *SJCRS_ClearWord(void) __asm__("SJCRS_Init");
int *SJCRS_ClearWord(void) {
    sjcrs_word = 0;
    return &sjcrs_word;  /* matching construct: no caller reads the result */
}


// src: DW4 src/cri/sjcrs.c SJCRS_Lock
void SJCRS_Lock(void) {
    SVM_Lock();
}


// src: DW4 src/cri/sjcrs.c SJCRS_Unlock
void SJCRS_Unlock(void) {
    SVM_Unlock();
}
