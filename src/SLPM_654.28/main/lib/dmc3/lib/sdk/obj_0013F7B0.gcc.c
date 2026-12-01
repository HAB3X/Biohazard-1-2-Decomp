// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0013F7B0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0013F858 ADXAMP_GetFrmLen
#define func_0013F860 ADXAMP_SetFrmPrd
#define func_0013F868 ADXAMP_GetFrmPrd
void func_0013F520();

int func_0013F7B0();

int func_0013F838();

void func_0013F840();

int func_0013F848();

void func_0013F850(char *p0, float f0);


// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F858
float func_0013F858(p0) char *p0; {
    return *(float *)(p0 + 36);
}


// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F860
void func_0013F860(char *p0, float f0) {
    *(float *)(p0 + 40) = f0;
}


// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F868
float func_0013F868(p0) char *p0; {
    return *(float *)(p0 + 40);
}
