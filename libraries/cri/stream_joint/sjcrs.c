// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjcrs.c */
/* CRI stream joints (SJ): the lock around them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjcrs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define sjcrs_svr_cnt rna_crs_lvl
#endif
#include "cri/svm.h"
#include "cri/sj.h"

extern int sjcrs_svr_cnt;
extern int sjcrs_word;
int *SJCRS_ClearWord(void) __asm__("SJCRS_Init");

/* Ends the pipes' locking part: clears its count of rounds in progress.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_Finish
void SJCRS_Finish(void) {
    sjcrs_svr_cnt = 0;
}

/* Counts one more library round in progress.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_BeginSvr
void SJCRS_BeginSvr(void) {
    sjcrs_svr_cnt++;
}

/* Counts one library round in progress fewer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_EndSvr
void SJCRS_EndSvr(void) {
    sjcrs_svr_cnt--;
}

/* Sets up the lock: clears one word. The symbol lists call it SJCRS_Init. */
// src: DW4 src/cri/sjcrs.c SJCRS_ClearWord

/* Starts the pipes' locking part by clearing its one stored value. CRI's own name for it is SJCRS_Init.
   Games: Both games.
   Versions: Japanese. */
int *SJCRS_ClearWord(void) {
    sjcrs_word = 0;
    return &sjcrs_word; /* match: the game leaves the address in the result register; no caller reads it. */
}

/* Takes the library lock around a change to a pipe, so two jobs cannot change it at once.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_Lock
void SJCRS_Lock(void) {
    SVM_Lock();
}

/* Gives back the lock taken by SJCRS_Lock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_Unlock
void SJCRS_Unlock(void) {
    SVM_Unlock();
}
