// cc: ee-gcc2.96 -O1 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc_o1.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001043A8 WatchDma
#define func_00104A98 sceDmaWatch
void func_001043A8();


// src: DMC3 src/lib/sdk/obj_001049E0.gcc_o1.c func_00104A98
int func_00104A98(p0, p1, p2, p3) char *p0; int p1; int p2; int p3; {
    int v0;
    if (p2 == 1) {
        v0 = ((unsigned int)*(int *)(p0 + 16) < (unsigned int)p1);
    } else {
        func_001043A8(p0, p1, p3);
        v0 = 0;
    }
    return v0;
}
