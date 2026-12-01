// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00178850.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0015AB90 LSC_SetFlowLimit
#define func_00178B48 MWSFLSC_SetFlowLimit
#define func_00178CA8 mwPlyGetDolbyDigitalWorkSize
#define func_00178D20 mwsst_GetWorkSizes
extern char D_00597390[];

extern char D_005973C0[];

int func_00175E88();

int func_00178778();

int func_00178AC0();

void func_00178AD8();

void func_001798E8();

int SFUO_AddWrite();

void func_0015A938();

int func_00178AC0();

void func_0015A9C8();

void func_00178AD8();

void func_0015AA60();

void func_00178AF0();

void func_0015AAF8();

void func_00178B08();

void func_0015AB90();


// src: DMC3 src/lib/sdk/obj_00178850.gcc.c func_00178B48
void func_00178B48(p0) char *p0; {
    int v0;
    int v1;
    v0 = *(int *)(p0 + 76);
    v1 = v0;
    if (v0 != 0) {
        func_0015AB90(v1);
        return;
    } else {
        return;
    }
}

int func_00178D20();


// src: DMC3 src/lib/sdk/obj_00178850.gcc.c func_00178CA8
int func_00178CA8() {
    char stk[0x10] __attribute__((aligned(16)));
    int tmp0;
    tmp0 = func_00178D20((stk + 0), ((stk + 0) + 4), ((stk + 0) + 8));
    return tmp0;
}
