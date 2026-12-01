// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00104338 WaitDma
#define func_00104A60 sceDmaSync
void func_00104338();


// src: DMC3 src/lib/sdk/obj_001049E0.gcc.c func_00104A60
int func_00104A60(p0, p1) char *p0; int p1; {
    int v0;
    if (p1 == 1) {
        v0 = (((unsigned int)*(int *)(p0 + 0) >> 8) & 1);
    } else {
        func_00104338();
        v0 = 0;
    }
    return v0;
}
