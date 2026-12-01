// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/findfp.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/newlib/newlib_stdio.h"
#include "dw4/string.h"
#include "dw4/newlib/newlib_mallocr.h"

#define NDYNAMIC 4
#define ENOMEM 12

void std(FILE *, int, int, struct _reent *);

void std(FILE *ptr, int flags, int file, struct _reent *data);

struct _glue *__sfmoreglue(struct _reent *d, int n);

FILE *__sfp(struct _reent *d);

void _cleanup_r(struct _reent *ptr);

void _cleanup(void);


// src: DW4 src/newlib/findfp.c __sinit
void __sinit(struct _reent *s) {
    s->__cleanup = _cleanup_r;
    s->__sdidinit = 1;
    std(&s->__sf[0], __SRD, 0, s);
    std(&s->__sf[1], __SWR | __SLBF, 1, s);
    std(&s->__sf[2], __SWR | __SNBF, 2, s);
    s->__sglue._next = 0;
    s->__sglue._niobs = 3;
    s->__sglue._iobs = s->__sf;
}
