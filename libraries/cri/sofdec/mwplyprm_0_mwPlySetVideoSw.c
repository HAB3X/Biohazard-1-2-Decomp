// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_0_mwPlySetVideoSw.c */
/* CRI Sofdec player: the decoder's "adjust Y16" condition. DW4's mwPlySetVideoSw has the same code.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"
#include "cri/sfd.h"

#define MPV_COND_ADJUST_Y16 5

// src: DW4 src/cri/mwplyprm.c mwPlySetVideoSw

/* Sets the picture decoder's "adjust Y16" setting (picture-decoder setting 5). Y is a point's brightness; in TV
   pictures it starts at 16 for black, and by CRI's name this setting adjusts for that. No code in either game calls
   it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name); Digimon World 4's decomp calls the same bytes
   mwPlySetVideoSw.
   Games: Both games.
   Versions: Japanese. */
void mwPlySetAdjustY16(MwsfdPly *ply, int value) {
    SFD_SetMpvCond(ply->sfd, MPV_COND_ADJUST_Y16, value);
}
