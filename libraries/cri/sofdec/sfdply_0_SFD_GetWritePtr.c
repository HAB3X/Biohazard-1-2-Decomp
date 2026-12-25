// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_GetWritePtr.c */
/* CRI Sofdec handles: where to supply data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Says where the next bytes of movie data should be written, through step 9 ("where can I write?") of stage 0, the
   decoder's input: fills `inf` with up to two pieces of free room. Out: 0, or an error; error 0xFF000134 (part 0x00,
   the movie decoder) for a decoder record that is not real or not in use, recorded and given back. mwPlySfdGetWritePtr
   calls it before each copy of movie data from the disc, mwPlyGetNumIbufRoom when the game asks how much room is free,
   and sfply_ResetHn when a decoder is reset.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_GetWritePtr
int SFD_GetWritePtr(void *sfd, SfdBufStat *inf) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000134);
    }
    return SFTRN_CallTrtTrif(h, 0, 9, (int)inf, 0);
}
