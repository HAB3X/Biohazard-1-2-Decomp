// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwplyprm_2_f2.c */
/* CRI Sofdec player: the sound volume.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00227F68[];

/* Gives the volume of a movie's sound, in tenths of a decibel as the sound player counts it (0 is full volume, below
   0 is quieter). 0 with an error report for an invalid player. It sits in the player's table of functions
   (mwsfd_if), but no code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwSfdGetOutVol
int mwSfdGetOutVol(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00227F68 /* "E1122606 mwSfdGetOutVol: handle is invalid." */);
        return 0;
    }
    return MWSFRNA_GetOutVol(ply);
}
