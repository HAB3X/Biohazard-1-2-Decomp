// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > strtod.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/strtod.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_mprec.h"

double _strtod_r(struct _reent *, const char *, char **);

double strtod(const char *s00, char **se);

double
_strtod_r(struct _reent *ptr ,
        const char *s00 ,
        char **se);

/* Reads a decimal number written as text, in double precision (the C library's strtod). In: `s00`, the text; `se`,
   where to put the place the number ended. Out: the number.
   Name: the C library's own name, as Digimon World 4's decomp has it. atof calls it; atof serves the C library's
   text reader (sscanf).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/strtod.c strtod
double strtod(const char *s00, char **se)  {
    return _strtod_r(_REENT, s00, se);
}

/* Reads a decimal number written as text, as a float (4 bytes, about 7 digits). In: `s00`, the text; `se`, where to
   put the place the number ended. Out: the number.
   Name: newlib's own name, as Digimon World 4's decomp has it. Who calls it: no C in the tree yet; parts of the game
   still in assembly may.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/strtod.c strtodf
float strtodf(const char *s00, char **se)
{
  return strtod (s00, se);
}
