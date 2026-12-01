// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00192CD0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00192D48 SFXINF_GetStmInf

// src: DMC3 src/lib/cri/misc/obj_00192CD0.gcc.c func_00192D48
int func_00192D48() {
    return 17;
}

extern char D_00598288[];

int func_00192DC0();
