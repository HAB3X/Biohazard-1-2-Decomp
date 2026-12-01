// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186908.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int a; int b; int pad; int c; int d[0x800]; } R;
extern R D_00269580[];
extern int func_001868C0(int, int *, int, int);

// src: SYPHON src/lib/func_00186908.c func_00186908
int func_00186908(int i) {
    int r;
    if (D_00269580[i].a == -1) return 1;
    r = func_001868C0(i, D_00269580[i].d, D_00269580[i].a, D_00269580[i].c);
    D_00269580[i].a = -1;
    D_00269580[i].c = 0;
    return r;
}
