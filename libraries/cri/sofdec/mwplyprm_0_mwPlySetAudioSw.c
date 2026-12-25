// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetAudioSw.c */
/* CRI Sofdec player: the sound switch.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define SFD_COND_AUDIO_SW 6

extern char D_00220F28[];

/* Switches a movie's sound on (1) or off (0). An invalid player is reported as an error. No code in either game calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetAudioSw
void mwPlySetAudioSw(MwsfdPly *ply, int sw) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220F28 /* "E1122617 mwPlySetAudioSw: handle is invalid." */);
        return;
    }
    SFD_SetCond(ply->sfd, SFD_COND_AUDIO_SW, sw);
}

