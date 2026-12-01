// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0018D9D0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0018D208 SFSET_GetCond
#define func_0018D9D0 sftim_HnVbIn
#define func_0018DA20 sftim_CntupHnVbIn
#define func_0018E5A8 sftim_UpdateTime
int func_0018D208();

void func_0018DA20();

void func_0018E5A8();


// src: DMC3 src/lib/cri/misc/obj_0018D9D0.gcc.c func_0018D9D0
int func_0018D9D0(p0) int p0; {
    int v0;
    int v1;
    func_0018DA20();
    v0 = func_0018D208(p0, 71);
    v1 = p0;
    if (v0 == 1) {
        func_0018E5A8(v1);
        return;
    } else {
        return v0;
    }
}
