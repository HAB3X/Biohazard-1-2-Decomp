// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_SetCompoMode.c */
/* CRI SFX: the composition mode.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Sets a converter's combining mode: how the see-through part of each picture is made.
   Name: CRI's, from Monster Hunter's symbol list. The movie player sets it when the game picks how a movie's
   see-through part is made, and the picture copy steps set it while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetCompoMode
void SFX_SetCompoMode(SfxHn *hn, int value) {
    hn->compo = value;
}
