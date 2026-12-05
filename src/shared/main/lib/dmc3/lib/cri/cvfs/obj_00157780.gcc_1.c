// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define func_00157948 MPS_Destroy
#define func_00157A18 sfmps_DestroySub

void func_00157948();

// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18
void func_00157A18()  {
    func_00157948();
}
