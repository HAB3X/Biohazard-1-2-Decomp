// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_001825C0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
typedef struct { char pad[0x50]; int ifc[0x4D]; } MC2Super;
extern MC2Cache D_00268048[];
extern MC2Super D_00211F98[];
extern int func_00186878(int, void *, int, int);

// src: SYPHON src/lib/func_001825C0.c func_001825C0
int func_001825C0(int idx, int n, int *err) {
    MC2Super *sb = &D_00211F98[idx];
    int hi = n / 0x10000;
    int lo = n / 0x100 - hi * 0x100;
    int v;
    if (D_00268048[idx].f804 != hi) {
        if (!func_00186878(idx, D_00268048[idx].buf, sb->ifc[hi], 1)) {
            *err = 0x8101006F;
            return 0;
        }
        D_00268048[idx].f804 = hi;
    }
    v = D_00268048[idx].buf[lo];
    if (v < 0) {
        *err = 0x81019001;
        return 0;
    }
    *err = 0;
    return v;
}
