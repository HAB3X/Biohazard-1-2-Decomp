// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014AAA0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00141AA0 ADXB_TakeSnapshot
#define func_0014AC20 ADXSJD_GetSpsdInfo
#define func_0014AC28 ADXSJD_TakeSnapshot
int func_0014AC00();


// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0014AC20
int func_0014AC20(p0) int p0; {
    return (p0 + 88);
}

void func_00141AA0();


// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0014AC28
void func_0014AC28(p0) char *p0; {
    func_00141AA0(*(int *)(p0 + 4));
}


// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0012D7A8
int func_0012D7A8() {
    return 0;
}

extern char D_005265CC[];

extern char D_005265D0[];

int func_0014AC60();
