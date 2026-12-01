// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0910.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3F1C4 D_00718684
#define D_00C3F1C8 D_00718688
#define D_00C3F1CC D_0071868C
#define D_00C3F1D0 D_00718690
#define D_00C3F1D4 D_00718694
#define func_00BC0910 R_set_mem_functions

extern char *(*D_00C3F1C4)();
extern void (*D_00C3F1C8)();
extern char *(*D_00C3F1CC)();
extern char *(*D_00C3F1D0)();
extern void (*D_00C3F1D4)();


// src: PES6 src/overlays/https/func_00BC0910.c func_00BC0910
void func_00BC0910(char *(*m)(), char *(*r)(), void (*f)()) {
    if (((m == 0) || (r == 0)) || (f == 0))
        return;
    D_00C3F1CC = m;
    D_00C3F1D0 = r;
    D_00C3F1D4 = f;
    D_00C3F1C4 = m;
    D_00C3F1C8 = f;
}
