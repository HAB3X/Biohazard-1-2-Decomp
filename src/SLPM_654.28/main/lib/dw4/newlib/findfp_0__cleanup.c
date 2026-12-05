// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/findfp.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/newlib/newlib_stdio.h"
#include "dw4/string.h"
#include "dw4/newlib/newlib_mallocr.h"

void _cleanup_r(struct _reent *ptr);

// src: DW4 src/newlib/findfp.c _cleanup
void _cleanup(void)  {
    _cleanup_r(_REENT);
}
