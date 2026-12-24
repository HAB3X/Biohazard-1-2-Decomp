// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > sprintf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/sprintf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_stdio.h"

#define INT_MAX 0x7fffffff


/* Writes formatted text into memory, for a given working record of the C library. Out: how many characters were
   written.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/sprintf.c _sprintf_r
int _sprintf_r(struct _reent *ptr, char *str, const char *fmt, ...) {
    int ret;
    va_list ap;
    FILE f;

    /* Dress the memory up as a file of practically endless size that is open for writing, and let the file printing
       routine do the work. Then add the end mark. */
    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._w = INT_MAX;
    f._data = ptr;
    va_start(ap, fmt);
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f._p = 0;
    return ret;
}


/* Writes formatted text into memory (the C library's sprintf): the format text is copied with each "%d", "%s" and so
   on replaced by the matching value. The game builds file names and on-screen numbers with it. In: `str`, where to
   write; `fmt`; then the values. Out: how many characters were written.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/sprintf.c sprintf
int sprintf(char *str, const char *fmt, ...) {
    int ret;
    va_list ap;
    FILE f;

    /* Dress the memory up as a file of practically endless size that is open for writing, and let the file printing
       routine do the work. Then add the end mark. */
    f._flags = __SWR | __SSTR;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._w = INT_MAX;
    f._data = _REENT;
    va_start(ap, fmt);
    ret = vfprintf(&f, fmt, ap);
    va_end(ap);
    *f._p = 0;
    return ret;
}
