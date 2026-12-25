// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_0_SFX_SetOptimizeSpeed.c */
/* CRI SFX: setting up the reader of picture user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sud.h"

/* Starts the part of the converter that reads the extra data stored with pictures.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the picture converter starts (SFX_Init).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetOptimizeSpeed (the same bytes as this function, under the donor's name)
void SFXSUD_Init(void) {
    SUD_Init();
}
