// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > sofdec > mwplyprm_1_f1.c */
/* CRI Sofdec player: reading the volume and choosing the picture track. From Digimon World 4's decomp
   (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

extern char D_00221368[];

/* Gives the volume of a movie's sound (MWSFRNA_GetOutVol). The sound player counts the volume in tenths of a decibel: 0
   is full volume, below 0 is quieter. 0 with an error report for an invalid player. It sits in the player's table of
   functions (mwsfd_if), but no code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/mwplyprm.c mwPlyGetAdxtHn (the same bytes as this function, under the donor's name)
int mwSfdGetOutVol(MwsfdPly *ply) {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_00221368 /* "E1122606 mwSfdGetOutVol: handle is invalid." */);
        return 0;
    }
    return MWSFRNA_GetOutVol(ply);
}

extern char D_002210D8[];

extern char D_00221108[];

/* Chooses which of a movie's picture tracks plays (a movie file can carry several). An invalid player is reported as an
   error, as is a track number the movie does not have. No code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioCh (the same bytes as this function, under the donor's name)
void mwPlySetVideoCh(MwsfdPly *ply, int ch)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002210D8 /* "E2080601 mwPlySetVideoCh: handle is invalid." */);
        return;
    }
    if (SFD_SetVideoCh(ply->sfd, ch) != 0) {
        MWSFSVM_Error(D_00221108 /* "E2080602 mwPlySetVideoCh: Invalid ch no." */);
        return; /* match: this return is needed for the bytes to match; it changes nothing the game does. */
    }
}
