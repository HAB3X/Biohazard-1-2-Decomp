// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > rand.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/rand.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_reent.h"

/* Sets the starting point of the C library's random number sequence. The same starting point always gives the same
   sequence. In: `seed`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/rand.c srand
void srand(unsigned int seed)  {
    _REENT->_new._reent._rand_next = seed;
}
