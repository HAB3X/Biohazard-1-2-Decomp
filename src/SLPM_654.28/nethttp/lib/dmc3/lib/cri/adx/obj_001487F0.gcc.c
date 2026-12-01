// cc: ee-gcc2.9-991111 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001487F0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0051E230 last_mfunc_ra
#define func_00148808 sceHTTPLibGetMemoryFunctionRA
#define func_00148818 xfree
#define func_00148940 sceHTTPFreeMemory
extern char D_0051E230[];


// src: DMC3 src/lib/cri/adx/obj_001487F0.gcc.c func_00148808
int func_00148808() {
    return *(int *)D_0051E230;
}

void func_00148818();


// src: DMC3 src/lib/cri/adx/obj_001487F0.gcc.c func_00148940
void func_00148940() {
    func_00148818();
}
