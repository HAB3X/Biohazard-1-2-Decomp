// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015A2E0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0052C274 htg_ci_dbg_out_lv
#define func_0015A368 htCiSetOutputDebugLevel
extern char D_0052C380[];

int func_0015A348();

extern char D_0052C270[];

int func_0015A358();

extern char D_0052C274[];


// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A368
void func_0015A368(p0) int p0; {
    *(int *)D_0052C274 = p0;
}

int func_0015A378();

void func_00128488();

void mpvhdec_AnalyUd();

void func_0015A4F0();

void func_0015A540();
