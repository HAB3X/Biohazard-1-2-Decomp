// cc: ee-gcc2.96 -O2 -G8
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sj/obj_0015E830.gcc_g8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005945D8 D_0021F4F0
#define func_0015E818 scePrintf
extern char D_005945D8[];

void func_0015E818();


// src: DMC3 src/lib/cri/sj/obj_0015E830.gcc_g8.c MWSFLIB_SetErrCode
void MWSFLIB_SetErrCode() __asm__("PS2RNA_SetPcmType");
void MWSFLIB_SetErrCode() {
    func_0015E818(D_005945D8);
}

void PS2RNA_GetTime(void *rna, int *ncount, int *tscale) {
    *ncount = 0;
    *tscale = 48000;
}
