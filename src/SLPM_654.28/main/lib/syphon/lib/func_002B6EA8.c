// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6EA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x88]; int f890; int f894; } MC2Cache;
typedef struct { char pad[0x170]; int f170; char pad2[0x10]; } MC2Super;
extern MC2Cache D_00268048[];
extern MC2Super D_00211F98[];
int __attribute__((weak, section(".dtors_drop"))) _sceMcFatReadFatData(int idx, int n, int *err);

/* stub: defined in same original TU */
// src: SYPHON src/lib/func_002B6EA8.c _sceMcFatGetFreeClust
int _sceMcFatGetFreeClust(int idx, int *err) {
    MC2Super *sb = &D_00211F98[idx];
    int i;
    *err = 0;
    for (;;) {
        for (i = D_00268048[idx].f890; i < sb->f170; i++) {
            int v = _sceMcFatReadFatData(idx, i, err);
            if (*err) return 0;
            if (!(v & 0x80000000)) {
                *err = 0;
                D_00268048[idx].f890 = i;
                return i;
            }
        }
        if (D_00268048[idx].f890 == 0) break;
        D_00268048[idx].f890 = 0;
    }
    *err = 0x8101001C;
    return 0;
}
