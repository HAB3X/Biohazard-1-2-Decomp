// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -fno-exceptions
/* BOTH GAMES | libraries > sony > not identified > Dk271AF8_scan.c */
/* Sony's device library (libdev): the error masks of the two VIFs.
   From Bokura no Kazoku's decomp (conor-sometimes/bokura-no-kazoku-decomp, used with the author's permission):
   src/Dk271AF8.cpp.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/common_2.h"

#define HWREG(a) (*(volatile u32 *)(a))

/* Sets which of VIF0's three kinds of fault it carries on past instead of stopping. (VIF0 is the unit that unpacks
   data for the first vector unit, VU0, a small maths processor.) In: three on/off switches, 1 to carry on: `mii`,
   for a "stop here" mark in its data; `me0`, for a transfer whose label does not fit; `me1`, for a command it does
   not know. Out: the
   value written.
   No C file in the tree calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272728
u32 write_VIF0_ERR(u32 mii, u32 me0, u32 me1) {
    u32 v = mii | (me0 << 1) | (me1 << 2);

    HWREG(0x10003820) = v; /* VIF0's fault-settings switch (the PS2 manual's VIF0_ERR) */
    return v;
}

/* Sets which of VIF1's three kinds of fault it carries on past, as write_VIF0_ERR does for VIF0. (VIF1 is the unit
   that unpacks drawing data for VU1 and the graphics chip.) In: the same three switches. Out: the value written.
   No C file in the tree calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: BOKURA src/Dk271AF8.cpp func_00272A58
u32 write_VIF1_ERR(u32 mii, u32 me0, u32 me1) {
    u32 v = mii | (me0 << 1) | (me1 << 2);

    HWREG(0x10003C20) = v; /* VIF1's fault-settings switch (VIF1_ERR) */
    return v;
}
