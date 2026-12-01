// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/ps2rna/obj_0015E5E0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005359A8 sfa_init_cnt
#define func_0015E7C0 SFA_Finish
void func_0015E628();

extern char D_005359A8[];

void func_0015E788();

void func_0015E798();

int func_0015E7A8();


// src: DMC3 src/lib/cri/ps2rna/obj_0015E5E0.gcc.c func_0015E7C0
int func_0015E7C0() {
    int tmp0;
    tmp0 = (*(int *)(D_005359A8 + 0) + -1);
    *(int *)(D_005359A8 + 0) = (*(int *)(D_005359A8 + 0) + -1);
    return tmp0;
}

extern char D_005359B0[];

int func_0015E7D8();
