// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00193240.gcc.c */
/* CRI SFX, the movie library's picture-conversion part (it turns decoded movie pictures into the colours the screen
   draws): storing the depth offset (Z offset) given to the pictures it makes, and which kind of colour table it holds.
   The colour table turns a picture's stored colour values into screen colours; the "kind" number says which table
   is loaded (100: one the program gave with SFX_SetCnvTable).
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193240.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

/* Stores the depth offset (Z offset) the picture-conversion part adds to the pictures it makes: how far in front of or
   behind other drawing the movie picture sits. The value is only stored here.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193328 (the same bytes as this function, under the donor's name)
void SFX_SetOutZoffset(SfxHn *hn, int value) {
    hn->zoffset = value;
}

/* Stores which kind of colour table the picture-conversion part holds (see the file top). SFX_SetCnvTable uses it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193420 (the same bytes as this function, under the donor's name)
void SFXSET_SetTblPtn(SfxHn *hn, int ptn) {
    hn->tblPtn = ptn;
}

/* Gives which kind of colour table the picture-conversion part holds (see the file top). It carries a sound
   decoder's name (AHX is CRI's other sound format) because that symbol table has the name for the same bytes; here
   it is the getter that goes with SFXSET_SetTblPtn.
   Name: from another Capcom game's symbol table (MMX-SYM), for identical code only (it reads a field at the same
   place).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193428 (the same bytes as this function, under the donor's name)
int AHXSJD_GetTrapDtLen(SfxHn *hn) {
    return hn->tblPtn;
}
