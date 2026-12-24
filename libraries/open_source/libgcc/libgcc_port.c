// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > libgcc_port.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/libgcc/libgcc.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


__asm__(".set nomove");

typedef long DItype;

typedef unsigned long UDItype;

typedef double DFtype;

extern UDItype __fixunsdfdi(DFtype a);

/* Turns a double-precision decimal number into a signed 64-bit whole number, by converting its size without the sign
   and putting the sign back. libgcc's own name for it is likely: __fixdfdi.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc.c __fixdfdi
DItype __fixdfdi(DFtype a)  {
  if (a < 0)
    return - __fixunsdfdi (-a);
  return __fixunsdfdi (a);
}

__asm__(".set nomove");

#include "libgcc/types_7.h"
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_PackFloat /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_UnpackFloat /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_UnpackDouble /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef SoftFloat_UnpackDouble /* merge_units */
