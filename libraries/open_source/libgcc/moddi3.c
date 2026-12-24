// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > libgcc > moddi3.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/libgcc/moddi3.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define __clz_tab __clz_tab_moddi3
#include "libgcc/libgcc_longlong.h"
#include "libgcc/softfloat.h"

const unsigned char __clz_tab[256] = {
    0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
};


/* Gives the remainder when one signed 64-bit whole number is divided by another; the remainder takes the sign of the
   first. The compiler calls it for `%` on signed 64-bit numbers.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/libgcc/moddi3.c __moddi3
long long __moddi3(long long u, long long v) {
    word_type c = 0;
    DWunion uu, vv;
    long long w;

    uu.ll = u;
    vv.ll = v;

    /* Make both numbers positive, remembering whether the first was negative. */
    if (uu.s.high < 0)
        c = ~c,
        uu.ll = __negdi2(uu.ll);
    if (vv.s.high < 0)
        vv.ll = __negdi2(vv.ll);

    /* Divide, keeping only the remainder, and put the sign back. */
    (void) __udivmoddi4(uu.ll, vv.ll, (UDWtype *) &w);
    if (c)
        w = __negdi2(w);

    return w;
}
