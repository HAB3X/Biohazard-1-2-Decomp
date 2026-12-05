// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sofdec/obj_00173C60.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define D_0053D7D0 mwsfd_libwork
#define func_00173FF8 MWSFLIB_GetLibWorkPtr

extern char D_0053D7D0[];

// src: DMC3 src/lib/cri/sofdec/obj_00173C60.gcc.c func_00173FF8
int func_00173FF8()  {
    return (int)D_0053D7D0;
}

int func_00173FF8();
