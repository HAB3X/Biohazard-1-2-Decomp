// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001498E0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0013F870 ADXB_SetAc3InSj
#define func_0013F8A0 ADXB_SetAc3DecSmpl
#define func_0013FA58 ADXB_SetAhxInSj
#define func_0013FA88 ADXB_SetAhxDecSmpl
#define func_00149940 ADXSJD_GetStat
#define func_00149948 ADXSJD_SetInSj
#define func_00149988 ADXSJD_SetOutSj
#define func_00149998 ADXSJD_SetMaxDecSmpl
void func_00128488();

void func_00141400();

void func_001431D8();

void func_001431F0();

void func_001498E0();


// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149940
int func_00149940(p0) char *p0; {
    return *(signed char *)(p0 + 1);
}

void func_0013F870();

void func_0013FA58();


// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149948
void func_00149948(p0, p1) int p0; int p1; {
    *(int *)((char *)p0 + 8) = p1;
    func_0013FA58(*(int *)((char *)p0 + 4));
    func_0013F870(*(int *)((char *)p0 + 4), p1);
}


// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149988
void func_00149988(p0, p1, p2) char *p0; int p1; int p2; {
    p1 = (p1 << 2);
    p0 = (p0 + p1);
    *(int *)(p0 + 12) = p2;
}

void func_0013F8A0();

void func_0013FA88();


// src: DMC3 src/lib/cri/adx/obj_001498E0.gcc.c func_00149998
void func_00149998(p0, p1) int p0; int p1; {
    *(int *)((char *)p0 + 56) = p1;
    func_0013FA88(*(int *)((char *)p0 + 4));
    func_0013F8A0(*(int *)((char *)p0 + 4), p1);
}

void func_0013F8C0();

void func_0013FB18();

void func_001499D8();

void func_00149720();

void func_00149A08();

int func_00141D70();

int func_00149A38();
