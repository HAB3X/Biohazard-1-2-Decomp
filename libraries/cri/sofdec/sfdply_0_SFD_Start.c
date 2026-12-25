// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_Start.c */
/* CRI Sofdec handles: starting a movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfply_Start(SfdPly *h);

/* Asks a movie to start playing (wanted state 4, playing); the decoder's rounds then move it there once it is ready.
   With setting 47 on ("only read the header"), it asks for standby (state 3) instead, so the movie only gets ready. The
   decoder is marked as having work to do. Out: 0; error 0xFF000132 (part 0x00, the movie decoder) for a decoder record
   that is not real or not in use, recorded and given back. mwPlySfdStart calls it when a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_Start
int SFD_Start(void *sfd) {
    SfdPly *h = sfd;
    int ret;

    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000132);
    }
    if (SFSET_GetCond(h, 47) == 1) {
        ret = SFPL2_Standby(h);
    } else {
        ret = sfply_Start(h);
    }
    h->pending = 1;
    return ret;
}
