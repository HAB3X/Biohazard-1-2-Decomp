// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps_scan2.c */
/* CRI stream splitter (MPS): setting up its work area.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   Words used here: the stream splitter (MPS) sorts the picture and sound packets of a movie file apart.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mps_ob.h" /* Outbreak's layout */

extern MpsWork *mps_work;
void mpslib_InitErr(MpsErr *err);

/* Lays out the stream splitters' work memory: clears it, sets up the shared error record, and marks every splitter as
   free. Runs once at start-up, from MPS_Init, when the game gets its movie player ready. In: `nhn`, how many
   splitters (one for each movie that can play at once); `work`, the memory. Out: 0.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_InitLibWork
int mpslib_InitLibWork(int nhn, MpsWork *work) {
    MpsHn *hn;
    int i;

    mps_work = work;
    /* Clear it, counted in four-byte words: 48 words (192 bytes) for each splitter record, and 4 words (16 bytes)
       for the shared error record and the count in front of them. */
    UTY_MemsetDword(work, 0, nhn * 48 + 4);
    mpslib_InitErr(&mps_work->err);
    mps_work->nhn = nhn;
    hn = mps_work->hn;
    for (i = 0; i < nhn; i++) {
        hn->stat = MPS_HN_FREE;
        hn++;
    }
    return 0;
}
