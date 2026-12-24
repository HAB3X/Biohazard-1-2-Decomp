// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > strtol.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/strtol.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_reent.h"
#include "cri/stdlib_2.h"

long _strtol_r(struct _reent *, const char *, char **, int);

long _strtol_r(struct _reent *rptr, const char *nptr, char **endptr, int base);

/* Reads a whole number written as text in a given base (the C library's strtol). In: `s`, the text; `ptr`, where to
   put the place the number ended; `base`, 2 to 36, or 0 to tell from the text. Out: the number.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/strtol.c strtol
long strtol(const char *s, char **ptr, int base)  {
    return _strtol_r(_REENT, s, ptr, base);
}
