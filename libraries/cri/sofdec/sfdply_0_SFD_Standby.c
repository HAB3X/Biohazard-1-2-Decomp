// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Standby.c */
/* CRI Sofdec handles: preparing a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Asks a movie to get ready without starting: it reads and decodes ahead, then waits on standby (decoder state 3) until
   started. Out: 0, or an error; error 0xFF000143 (part 0x00, the movie decoder) for a decoder record that is not real
   or not in use, recorded and given back. mwPlySfdStandby calls it when the game readies a movie before showing it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_Standby
int SFD_Standby(void *sfd) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000143);
    }
    return SFPL2_Standby(h);
}
