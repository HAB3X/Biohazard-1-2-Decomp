// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014A8A0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00141980 ADXB_GetFormat
#define func_001419B8 ADXB_GetSfreq
#define func_0014A958 ADXSJD_SetTrapDtLen
#define func_0014A960 ADXSJD_GetTrapDtLen
#define func_0014A998 ADXSJD_GetFormat
#define func_0014A9B0 ADXSJD_GetSfreq
void func_0014A938();

int func_0014A940();

void func_0014A948();

int func_0014A950();


// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A958
void func_0014A958(p0, p1) char *p0; int p1; {
    *(int *)(p0 + 68) = p1;
}


// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A960
int func_0014A960(p0) char *p0; {
    return *(int *)(p0 + 68);
}

void func_00141980();


// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A998
void func_0014A998(p0) char *p0; {
    func_00141980(*(int *)(p0 + 4));
}

void func_001419B8();


// src: DMC3 src/lib/sdk/obj_0014A8A0.gcc.c func_0014A9B0
void func_0014A9B0(p0) char *p0; {
    func_001419B8(*(int *)(p0 + 4));
}
