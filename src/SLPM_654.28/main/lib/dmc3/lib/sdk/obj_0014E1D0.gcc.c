// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014E1D0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0014E318 ADXSTM_GetReadFlg
int func_0014E2D8();

extern char D_00528774[];

void func_0014E308();


// src: DMC3 src/lib/sdk/obj_0014E1D0.gcc.c func_0014E318
int func_0014E318(p0) char *p0; {
    return *(signed char *)(p0 + 2);
}

extern char D_00528770[];

void func_0014DE98();

int func_001621E0();

void func_0014E320();

void func_001446F0();

void func_0014E3A8();

int func_00158448();

int func_0014E4C0();
