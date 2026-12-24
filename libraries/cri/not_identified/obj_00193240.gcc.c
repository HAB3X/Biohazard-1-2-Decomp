// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00193240.gcc.c */
/* CRI SFX: the Z offset and the kind of colour table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193240.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_00193328 SFX_SetOutZoffset
#define func_00193420 SFXSET_SetTblPtn
#define func_00193428 AHXSJD_GetTrapDtLen
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Stores an offset used in a picture-conversion worker's output.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193328
void func_00193328(SfxHn *hn, int value) {
    hn->zoffset = value;
}

/* Stores which kind of colour table a picture-conversion worker holds.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193420
void func_00193420(SfxHn *hn, int ptn) {
    hn->tblPtn = ptn;
}

/* Gives which kind of colour table a picture-conversion worker holds.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193428
int func_00193428(SfxHn *hn) {
    return hn->tblPtn;
}
