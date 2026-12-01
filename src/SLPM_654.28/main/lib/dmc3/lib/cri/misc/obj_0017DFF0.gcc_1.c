// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017DFF0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define SFX_GetMaxAlpha SFBUF_RingGetWrite
#define func_0017E070 SFBUF_RingGetFreeSiz
int func_0017E010();

void SFX_GetMaxAlpha();


// src: DMC3 src/lib/cri/misc/obj_0017DFF0.gcc.c func_0017E070
int func_0017E070(p0, p1) int p0; int p1; {
    char stk[0x20] __attribute__((aligned(16)));
    SFX_GetMaxAlpha(p0, p1, (stk + 0));
    return (*(int *)((stk + 0) + 4) + *(int *)((stk + 0) + 12));
}
