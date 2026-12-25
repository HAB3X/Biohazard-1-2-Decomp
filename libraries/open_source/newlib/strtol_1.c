// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > strtol_1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/strtol.c.
   The function below compiles to the same bytes as Outbreak's. DW4's file is strtol.c, but the game's symbol lists
   and its code (it calls _strtoul_r) show this function is strtoul.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_reent.h"
#include "cri/stdlib_2.h"

unsigned long _strtoul_r(struct _reent *rptr, const char *nptr, char **endptr, int base);

/* Reads a whole number with no minus sign written as text in a given base (the C library's strtoul). It hands the
   work to _strtoul_r. In: `s`, the text; `ptr`, where to put the place the number ended; `base`, 2 to 36, or 0 to
   tell from the text (a leading 0x is base 16, a leading 0 base 8). Out: the number.
   Name: the C library's own name, the symbol it is linked under (Digimon World 4's decomp has the same bytes as
   strtol). Who calls it: no C in the tree yet; parts of the game still in assembly may.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/strtol.c strtol (the same bytes as this function, under the donor's name)
unsigned long strtoul(const char *s, char **ptr, int base)  {
    return _strtoul_r(_REENT, s, ptr, base);
}
