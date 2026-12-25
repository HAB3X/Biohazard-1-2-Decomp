// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetEmptyBpicSkip.c */
/* CRI Sofdec player: skipping empty B pictures.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define SFD_COND_EMPTY_BPIC_SKIP 7

extern char D_00221430[];

/* Sets whether empty in-between pictures may be skipped. By CRI's names mode 1 allows it; the decoder's setting 7 is
   given "mode is not 1" (0 for mode 1, else 1), so the decoder counts the other way round. An invalid player is
   reported as an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetEmptyBpicSkip
void mwPlySetEmptyBpicSkip(MwsfdPly *ply, int mode) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221430 /* "E1122627: mwPlySetEmptyBpicSkip: handle is invalid." */);
        return;
    }
    SFD_SetCond(mwPlyGetSfdHn(ply), SFD_COND_EMPTY_BPIC_SKIP, mode != 1);
}
