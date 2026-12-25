// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjcrs.c */
/* CRI stream joints (SJ): the lock around them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjcrs.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's symbol lists use the sound library's name, rna_crs_lvl, for the same count */
#define sjcrs_svr_cnt rna_crs_lvl
#endif
#include "cri/svm.h"
#include "cri/sj.h"

extern int sjcrs_svr_cnt;
extern int sjcrs_word;
/* The function below is written as SJCRS_ClearWord but links under CRI's name, SJCRS_Init (the __asm__ part gives
   the name the machine code uses). */
int *SJCRS_ClearWord(void) __asm__("SJCRS_Init");

/* Ends the pipes' locking part: clears its count of rounds in progress. (A round is one pass of the library's
   regular background work, which feeds sound and film data through the pipes.)
   Name: CRI's, from Onimusha: Dawn of Dreams' symbol list.
   No code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_Finish
void SJCRS_Finish(void) {
    sjcrs_svr_cnt = 0;
}

/* Counts one more library round (one pass of its regular background work) in progress, at the start of a round.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_BeginSvr
void SJCRS_BeginSvr(void) {
    sjcrs_svr_cnt++;
}

/* Counts one library round in progress fewer, at the end of a round.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_EndSvr
void SJCRS_EndSvr(void) {
    sjcrs_svr_cnt--;
}

/* Starts the pipes' locking part by clearing its one stored value. Out: where that value is kept (no caller reads it).
   Name: CRI's SJCRS_Init, from Capcom Fighting Evolution's symbol list; written as SJCRS_ClearWord in the C.
   No code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_ClearWord
int *SJCRS_ClearWord(void) {
    sjcrs_word = 0;
    return &sjcrs_word; /* match: the game leaves the address as the answer; no caller reads it. */
}

/* Takes the library lock around a change to a pipe, so two parts of the game running at the same time (the main
   code and the background work) cannot change it at once.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_Lock
void SJCRS_Lock(void) {
    SVM_Lock();
}

/* Gives back the library lock, after a change to a pipe.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjcrs.c SJCRS_Unlock
void SJCRS_Unlock(void) {
    SVM_Unlock();
}
