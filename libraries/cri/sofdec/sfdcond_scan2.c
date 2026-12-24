// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdcond_scan2.c */
/* CRI Sofdec: the conditions a reset goes back to, reading a condition, the playback counts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfset_IsCondValid(SfdPly *hn, int index, int value);

/* Stores one numbered setting in the set a decoder goes back to when it is reset, if the value is allowed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c sfset_SetUsrCond
void sfset_SetUsrCond(SfdPly *hn, int index, int value) {
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond2[index] = value;
    }
}

/* Gives one numbered setting from a decoder's working set.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFSET_GetCond
int SFSET_GetCond(void *sfd, int index) {
    SfdPly *hn = sfd;
    return hn->cond[index];
}

/* Gives a decoder's running counts for the movie it is playing. Out: 0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetPlyInf
int SFD_GetPlyInf(void *sfd, SfdPlyInf *out) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000119);
    }
    *out = hn->plyInf;
    return 0;
}
