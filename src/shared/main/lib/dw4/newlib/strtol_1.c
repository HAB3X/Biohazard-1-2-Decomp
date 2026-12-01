// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/strtol.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define _strtol_r _strtoul_r
#include "dw4/newlib/newlib_reent.h"
#include "dw4/stdlib.h"

long _strtol_r(struct _reent *, const char *, char **, int);
#define LONG_MAX_64 0x7fffffffffffffffL
#define LONG_MIN_64 (-0x7fffffffffffffffL - 1)

extern const unsigned char _ctype_[];
#define CT(c) (_ctype_ + 1)[c]
#define CT_UPPER 0x1
#define CT_ALPHA 0x3
#define CT_DIGIT 0x4
#define CT_SPACE 0x8

long _strtol_r(struct _reent *rptr, const char *nptr, char **endptr, int base);


// src: DW4 src/newlib/strtol.c strtol
long strtol(const char *s, char **ptr, int base) __asm__("strtoul");
long strtol(const char *s, char **ptr, int base) {
    return _strtol_r(_REENT, s, ptr, base);
}
