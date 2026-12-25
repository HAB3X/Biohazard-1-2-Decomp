// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdcond_scan.c */
/* CRI Sofdec: setting a condition, the server's times, an element's handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfset_IsCondValid(SfdPly *hn, int index, int value);

/* Stores one numbered setting in a decoder's working set, if sfset_IsCondValid allows the value. SFD_SetCond,
   SFD_SetAudioCh, SFD_SetVideoCh and the sound stage call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFSET_SetCond
void SFSET_SetCond(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond[index] = value;
    }
}

/* Copies a decoder's record of how long its rounds took (for each of 6 kinds of round: the total, shortest and longest
   time and the count, in ticks of CRI's running clock, UTY_GetTmr), with the first entry made to cover the next three
   as well. Out: 0; error 0xFF00011A (part 0x00, the movie decoder) for a decoder record that is not real or not in use,
   recorded and given back. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Gives the record of the library underneath one of a decoder's stages; 0 when the stage has none. SFD_GetTrHn calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
