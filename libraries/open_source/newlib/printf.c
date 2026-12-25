// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > printf.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/printf.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_stdio.h"


/* Writes formatted text to the standard output, for a given working record of the C library. Out: how many characters
   were written.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/printf.c _printf_r
int _printf_r(struct _reent *ptr, const char *fmt, ...) {
    va_list ap;
    int ret;

    va_start(ap, fmt);
    ret = _vfprintf_r(ptr, ptr->_stdout, fmt, ap);
    va_end(ap);
    return ret;
}


/* Writes formatted text to the standard output, which on this console is the developers' console. A player never sees
   it. In: `fmt`, the text with places for values; then the values. Out: how many characters were written.
   Name: the C library's own name, as Digimon World 4's decomp has it. Many parts of the game print developer
   messages with it (start-up, settings, file systems).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/printf.c printf
int printf(const char *fmt, ...) {
    va_list ap;
    int ret;

    _REENT->_stdout->_data = _REENT;
    va_start(ap, fmt);
    ret = vfprintf(_REENT->_stdout, fmt, ap);
    va_end(ap);
    return ret;
}
