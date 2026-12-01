// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00188F90.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00188418 viBufBeginPut
#define func_00188508 viBufEndPut
#define func_00188FF8 sfmpvp_PutVibuf
#define func_00189390 copy2area
void func_00188418();

void func_00188508();

int func_00189390();


// src: DMC3 src/lib/cri/misc/obj_00188F90.gcc.c func_00188FF8
int func_00188FF8(p0, p1, p2) int p0; int p1; int p2; {
    char stk[0x10] __attribute__((aligned(16)));
    int tmp4;
    func_00188418(p0, (stk + 0), ((stk + 0) + 4), ((stk + 0) + 8), ((stk + 0) + 12));
    tmp4 = func_00189390(((*(int *)((stk + 0) + 0) & 0xfffffff) | 0x20000000), *(int *)((stk + 0) + 4), ((*(int *)((stk + 0) + 8) & 0xfffffff) | 0x20000000), *(int *)((stk + 0) + 12), p1, p2, 0, 0);
    func_00188508(p0, tmp4);
    return tmp4;
}
