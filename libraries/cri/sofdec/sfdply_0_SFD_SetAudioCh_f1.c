// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > sfdply_0_SFD_SetAudioCh_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md. */

#include "cri/sfdply.h"

/* Chooses which of a movie's sound tracks plays (`value`, counted from 0): stores it as the decoder's setting 30
   ("sound track"). Out: 0; error 0xFF000145 (part 0x00, the movie decoder) for a decoder record that is not real or not
   in use, recorded and given back. mwPlySetAudioCh passes the game's choice on.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name). */
// src: DW4 src/cri/sfdply.c SFD_SetAudioCh
int SFD_SetAudioCh(void *sfd, int value)  {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return SFLIB_SetErr(0, 0xFF000145);
    }
    SFSET_SetCond(h, 30, value);
    return 0;
}
