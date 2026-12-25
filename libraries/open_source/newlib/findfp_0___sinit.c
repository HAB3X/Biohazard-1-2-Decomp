// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > findfp_0___sinit.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/findfp.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_mallocr.h"

void std(FILE *, int, int, struct _reent *);

void std(FILE *ptr, int flags, int file, struct _reent *data);

void _cleanup_r(struct _reent *ptr);

/* Sets up the C library's three standard files the first time any file function is used: input (read), output (written
   a line at a time) and errors (written at once). In: `s`, the library's working record.
   Name: newlib's own name, as Digimon World 4's decomp has it. On the PS2 the standard output goes to the
   developers' console; a player never sees it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/findfp.c __sinit
void __sinit(struct _reent *s)  {
    s->__cleanup = _cleanup_r;
    s->__sdidinit = 1;
    std(&s->__sf[0], __SRD, 0, s);
    std(&s->__sf[1], __SWR | __SLBF, 1, s);
    std(&s->__sf[2], __SWR | __SNBF, 2, s);
    s->__sglue._next = 0;
    s->__sglue._niobs = 3;
    s->__sglue._iobs = s->__sf;
}
