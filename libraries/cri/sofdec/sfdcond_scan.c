// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdcond_scan.c */
/* CRI Sofdec: setting a condition, the server's times, an element's handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfset_IsCondValid(SfdPly *hn, int index, int value);

/* Stores one numbered setting in a decoder's working set, if the value is allowed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFSET_SetCond
void SFSET_SetCond(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond[index] = value;
    }
}

/* Gives the record of how long a decoder's rounds took, with the first entry made to cover the next three as well
   (sum, shortest, longest, count). Out: 0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetTmrInf
int SFD_GetTmrInf(SfdPly *hn, SfdTmrInf *inf) {
    int i;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF00011A);
    }
    *inf = hn->tmr;
    for (i = 1; i < 4; i++) {
        inf->tsum[0].sum += inf->tsum[i].sum;
        inf->tsum[0].min = (inf->tsum[i].min < inf->tsum[0].min) ? inf->tsum[i].min : inf->tsum[0].min;
        inf->tsum[0].max = (inf->tsum[0].max < inf->tsum[i].max) ? inf->tsum[i].max : inf->tsum[0].max;
        inf->tsum[0].count += inf->tsum[i].count;
    }
    return 0;
}

/* Gives the record of the library underneath one of a decoder's stages; 0 when the stage has none.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFSET_GetTrHn
void SFSET_GetTrHn(SfdPly *hn, int index, int *out) {
    int *value = hn->trn[index].hn.obj;

    if (value == 0) {
        *out = 0;
        return;
    }
    *out = *value;
}
