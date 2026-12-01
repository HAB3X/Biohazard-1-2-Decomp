// cc: ee-gcc2.96 -O2 -G8
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00177750.gcc_g8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00175E88 MWSFD_IsEnableHndl
#define func_00176DD8 MWSFSFX_GetSfxHn
#define func_00177750 MWSFD_SetMaxAlpha
#define func_001777B8 MWSFD_GetMaxAlpha
#define func_001798E8 MWSFSVM_Error
#define func_00193338 SFX_SetMaxAlpha
#define flGetMatrixWithoutScale SFX_GetMaxAlpha
extern char D_00221D28[];

int func_00175E88();

int func_00176DD8();

void func_001798E8();

void func_00193338();


// src: DMC3 src/lib/sdk/obj_00177750.gcc_g8.c func_00177750
void func_00177750(p0, p1) int p0; int p1; {
    int v0;
    int v1;
    int tmp0;
    int tmp1;
    v0 = p1;
    tmp0 = func_00175E88();
    v1 = p0;
    if (tmp0 == 0) {
        func_001798E8(D_00221D28);
        return;
    } else {
        tmp1 = func_00176DD8(v1);
        func_00193338(tmp1, v0);
        return;
    }
}

extern char D_00221D58[];

void flGetMatrixWithoutScale();


// src: DMC3 src/lib/sdk/obj_00177750.gcc_g8.c func_001777B8
int func_001777B8(p0) int p0; {
    int v0;
    int tmp0;
    int tmp1;
    tmp0 = func_00175E88();
    v0 = p0;
    if (tmp0 == 0) {
        func_001798E8(D_00221D58);
        return 0;
    } else {
        tmp1 = func_00176DD8(v0);
        flGetMatrixWithoutScale(tmp1);
        return;
    }
}
