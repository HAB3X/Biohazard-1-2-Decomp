// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014A3E0.gcc.c */
/* CRI SFX: the colour adjustment.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014A3E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Stores a picture-conversion worker's colour adjustment.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A3E0.gcc.c func_0014A850 (the same bytes as this function, under the donor's name)
void SFX_SetColAdj(SfxHn *hn, int value) {
    hn->colAdj = value;
}

/* Gives a picture-conversion worker's colour adjustment.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014A3E0.gcc.c func_0014A858 (the same bytes as this function, under the donor's name)
int SFX_GetColAdj(SfxHn *hn) {
    return hn->colAdj;
}
