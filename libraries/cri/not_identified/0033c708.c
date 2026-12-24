// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > 0033c708.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0033c708.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/globals_2.h"

/* Sets the unit width of a movie's picture conversion (SFX: the part of the movie player that turns decoded pictures
   into what the screen shows): stores it in the fifth number of the conversion's record. The movie player runs it
   while it sets up a movie. In: `a0`, the record; `a1`, the width.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/0033c708.c SetField_4_35FC78 (God Hand's name for the same code)
void SFX_SetUnitWidth(int *a0, int a1)  { a0[4] = a1; }
