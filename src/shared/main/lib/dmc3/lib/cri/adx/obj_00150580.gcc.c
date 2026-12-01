// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00150580.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00150CF8 ADXT_StartMem
#define func_00150D10 ADXT_StartMem2
int func_00150668();

void func_00150670();

void func_0014A8B8();

void func_00150678();

int func_001506C8();

void func_0014A918();

void func_001506D0();

void func_0014A888();

void func_00150AF0();

int func_00150B08();

void func_0014A8A0();

void func_00150B10();

void func_00150C20();

void func_00150CD8();

void func_00150D10();


// src: DMC3 src/lib/cri/adx/obj_00150580.gcc.c func_00150CF8
void func_00150CF8(p0, p1) int p0; int p1; {
    func_00150D10(p0, p1, 0x40000000);
}
