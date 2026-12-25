// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > findfp_0__cleanup_r.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/findfp.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_stdio.h"
#include "cri/string_2.h"
#include "libc/newlib_mallocr.h"

/* Writes out everything the C library's files are still holding, for one working record of the library.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/findfp.c _cleanup_r
void _cleanup_r(struct _reent *ptr)  {
    _fwalk(ptr, fflush);
}
