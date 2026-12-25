// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxa_2.c */
/* CRI SFX, depth part (SFXZ): its set-up. DW4's SFXA_Init has the same shape.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxzmv_InitLibWork(void);

/* Starts the depth part of the converter library.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the picture converter starts (SFX_Init).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c SFXA_Init (the same bytes as this function, under the donor's name)
void SFXZ_Init(void) {
    sfxzmv_InitLibWork();
}
