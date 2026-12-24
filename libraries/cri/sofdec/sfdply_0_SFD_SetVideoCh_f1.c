// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdply_0_SFD_SetVideoCh_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/sfdply.h"

int SFD_SetCond__as_SFSET_SetCond(void *sfd, int index, int value) __asm__("SFSET_SetCond");

/* Chooses which of a movie's picture tracks plays. Out: 0, or an error for an invalid decoder record.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_SetVideoCh
int SFD_SetVideoCh(void *sfd, int value)  {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000146);
    }
    SFD_SetCond__as_SFSET_SetCond(h, 29, value);
    return 0;
}
