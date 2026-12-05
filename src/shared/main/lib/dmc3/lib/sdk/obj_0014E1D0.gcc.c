// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014E1D0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define func_0014E318 ADXSTM_GetReadFlg

// src: DMC3 src/lib/sdk/obj_0014E1D0.gcc.c func_0014E318
int func_0014E318(p0) char *p0;  {
    return *(signed char *)(p0 + 2);
}
