// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0013ED80.gcc_1.c */
/* CRI SFX: reading back the Z scale.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0013ED80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Gives the Z scale set on a movie picture converter (SFX). Z is depth, how far into the screen a point is: the
   converter can turn a movie picture into depth values for the graphics chip, and the Z scale and Z offset are its two
   settings for that. The scale starts at 1 (sfx_InitHn). Runs when the game's movie player asks for it
   (mwPlyFxGetOutZscale).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_sampling_frequency (the same bytes as this function, under the donor's name)
int SFX_GetOutZscale(SfxHn *hn) {
    return hn->zscale;
}
