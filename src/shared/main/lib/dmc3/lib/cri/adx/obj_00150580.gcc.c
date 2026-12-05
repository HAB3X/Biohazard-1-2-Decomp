// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00150580.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define func_00150CF8 ADXT_StartMem
#define func_00150D10 ADXT_StartMem2

void func_00150D10();

// src: DMC3 src/lib/cri/adx/obj_00150580.gcc.c func_00150CF8
void func_00150CF8(p0, p1) int p0; int p1;  {
    func_00150D10(p0, p1, 0x40000000);
}
