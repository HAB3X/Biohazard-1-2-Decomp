// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_0_mwPlyEntryDecSkipCb_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

/* Registers a function the decoder calls when it skips a picture (decoder setting 37).
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. as mwPlyEntryDecExecCb.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlyEntryDecSkipCb
void mwPlyEntryDecSkipCb(MwsfdPly *ply, int value)  {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 37, value);
    }
}
