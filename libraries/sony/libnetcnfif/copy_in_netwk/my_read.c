// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > my_read.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BCA38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "libgcc/types_7.h"
extern int D_006B9660;
extern int sceMc2ReadFile(int h, int a, int b, int c, int d);


/* The "read from a file" step the network settings driver uses for memory cards: reads through the library's card
   connection. Out: the read's result.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_002BCA38.c my_read
int my_read(int unused0, int unused1, int a, int b, int c, int d) {
    return sceMc2ReadFile(D_006B9660, a, b, c, d);
}
