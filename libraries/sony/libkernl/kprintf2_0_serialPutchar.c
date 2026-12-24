// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > kprintf2_0_serialPutchar.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

void serialPutchar(int c);

int kputchar(int c);

/* Sends one character to the console's serial port, turning each "new line" into the pair "return, new line" that
   serial screens expect. In: `c`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/kprintf2.c serialPutchar
void serialPutchar(int c)  {
    if (c == '\n') {
        kputchar('\r');
        kputchar('\n');
        return;
    }
    kputchar(c);
}
