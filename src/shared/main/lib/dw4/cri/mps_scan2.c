// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"

extern MpsWork *mps_work;

int mpslib_InitLibWork(int nhn, MpsWork *work);

void mpslib_InitErr(MpsErr *err);

// src: DW4 src/cri/mps.c mpslib_InitLibWork
int mpslib_InitLibWork(int nhn, MpsWork *work)  {
    MpsHn *hn;
    int i;

    mps_work = work;
    UTY_MemsetDword(work, 0, nhn * 48 + 4); /* 192-byte handles in Outbreak */
    mpslib_InitErr(&mps_work->err);
    mps_work->nhn = nhn;
    hn = mps_work->hn;
    if (nhn > 0) {
        i = nhn;
        do {
            hn->stat = MPS_HN_FREE;
            hn++;
        } while (--i != 0);
    }
    return 0;
}

void mpslib_InitErr(MpsErr *err);
