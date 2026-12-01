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


// src: DW4 src/newlib/findfp.c _cleanup_r
void _cleanup_r(struct _reent *ptr) {
    _fwalk(ptr, fflush);
}

void _cleanup(void);

void __sinit(struct _reent *s);
