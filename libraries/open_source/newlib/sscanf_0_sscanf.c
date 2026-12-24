// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > sscanf_0_sscanf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/sscanf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_stdio.h"
#include "cri/string_2.h"

int eofread(void *cookie, char *buf, int len);

int eofread(void *cookie, char *buf, int len);


/* Reads values out of a text following a pattern: the reverse of sprintf (the C library's sscanf). In: `str`, the
   text; `fmt`, the pattern; then the places to store the values. Out: how many values were stored.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/sscanf.c sscanf
int sscanf(const char *str, const char *fmt, ...) {
    int ret;
    va_list ap;
    FILE f;

    /* Dress the text up as a file that is open for reading and already holds everything, and let the file reading
       routine do the work. */
    f._flags = __SRD;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._r = strlen(str);
    f._read = eofread;
    f._ub._base = 0;
    f._lb._base = 0;
    f._data = _REENT;
    va_start(ap, fmt);
    ret = __svfscanf(&f, fmt, ap);
    va_end(ap);
    return ret;
}
