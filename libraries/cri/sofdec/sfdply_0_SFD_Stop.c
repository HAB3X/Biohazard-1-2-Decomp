// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Stop.c */
/* CRI Sofdec handles: stopping a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Stops a movie and makes its decoder ready for the next one, and marks it as having work to do. Out: 0, or an error
   from stopping; error 0xFF000133 (part 0x00, the movie decoder) for a decoder record that is not real or not in use,
   recorded and given back. mwSfdStopDec, MWSFPLY_ReqStartFname and MWSFCRE_ResetSfdHn call it when the game stops a
   movie or starts another.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_Stop
int SFD_Stop(void *sfd) {
    SfdPly *h = sfd;
    int ret;

    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000133);
    }
    ret = SFPLY_Stop(h);
    h->pending = 1;
    return ret;
}
