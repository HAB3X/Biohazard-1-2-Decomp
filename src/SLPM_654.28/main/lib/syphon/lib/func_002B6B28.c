// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6B28.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
extern MC2Cache D_00268048[];
extern int func_001868C0(int, void *, int, int);

// src: SYPHON src/lib/func_002B6B28.c _sceMcFatFlushFatCache
int _sceMcFatFlushFatCache(int idx) {
    if (D_00268048[idx].f800 > 0 && D_00268048[idx].f894 == 1) {
        if (!func_001868C0(idx, D_00268048[idx].buf2, D_00268048[idx].f800, 1)) return 0;
    }
    D_00268048[idx].f894 = 0;
    return 1;
}
