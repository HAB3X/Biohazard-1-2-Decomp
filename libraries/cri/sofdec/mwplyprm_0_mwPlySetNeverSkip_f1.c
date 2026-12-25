// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlySetNeverSkip_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

/* Switches "never skip a picture" on (1) or off (decoder setting 39). No code in File 1 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetNeverSkip
void mwPlySetNeverSkip(MwsfdPly *ply, int on)  {
    void *sfd = ply->sfd;

    if (on == 1) {
        SFD_SetCond(sfd, 39, 1);
        return;
    }
    SFD_SetCond(sfd, 39, 0);
}
