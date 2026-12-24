// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00193240.gcc.c */
/* CRI SFX: the Z offset and the kind of colour table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193240.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Stores an offset used in a picture-conversion worker's output.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193328 (the same bytes as this function, under the donor's name)
void SFX_SetOutZoffset(SfxHn *hn, int value) {
    hn->zoffset = value;
}

/* Stores which kind of colour table a picture-conversion worker holds.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193420 (the same bytes as this function, under the donor's name)
void SFXSET_SetTblPtn(SfxHn *hn, int ptn) {
    hn->tblPtn = ptn;
}

/* Gives which kind of colour table a picture-conversion worker holds.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193428 (the same bytes as this function, under the donor's name)
int AHXSJD_GetTrapDtLen(SfxHn *hn) {
    return hn->tblPtn;
}
