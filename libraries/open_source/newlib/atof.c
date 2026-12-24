// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > atof.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_5.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

extern int strtod(int, int);

/* Reads a decimal number written as text, such as "3.5" (the C library's atof).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_5.c atof
int atof(int a0)  {
    return strtod(a0, 0);
}

extern long strtol(const char* s, char** end, int base);

/* Reads a whole number written as text in base ten, such as "42" (the C library's atoi).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_5.c atoi
int atoi(const char* s)  {
    return (int)strtol(s, 0, 10);
}
