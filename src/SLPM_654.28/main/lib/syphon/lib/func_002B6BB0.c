// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002B6BB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_00512C88 D_00268048
#define func_002B6A00 func_001825C0
#define func_002BACB8 func_00186878
#define func_002BAD00 func_001868C0
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
extern MC2Cache D_00512C88[];
extern int func_002B6A00(int, int, int *);
/* a stub with a body, as in the donor: the code below compiles to the game's bytes only when the TU defines it.
   Its section is discarded at link; the game's _sceMcFatFlushFatCache is the one called. */
int __attribute__((weak, section(".discard.stub"))) _sceMcFatFlushFatCache(int idx) { return 0; }
extern int func_002BAD00(int, void *, int, int);
extern int func_002BACB8(int, void *, int, int);
// src: SYPHON src/lib/func_002B6BB0.c _sceMcFatReadFatData
int _sceMcFatReadFatData(int idx, int n, int *err) {
    int lo = n % 256;
    int sec = func_002B6A00(idx, n, err);
    if (*err) return 0;
    if (D_00512C88[idx].f800 != sec) {
        if (!_sceMcFatFlushFatCache(idx)) {
            *err = 0x8101006F;
            return 0;
        }
        if (D_00512C88[idx].f800 > 0 && D_00512C88[idx].f894 == 1) {
            if (!func_002BAD00(idx, D_00512C88[idx].buf2, sec, 1)) {
                *err = 0x8101006F;
                return 0;
            }
        }
        if (!func_002BACB8(idx, D_00512C88[idx].buf2, sec, 1)) {
            *err = 0x8101006F;
            return 0;
        }
        D_00512C88[idx].f800 = sec;
    }
    sec = D_00512C88[idx].buf2[lo];
    *err = 0;
    return sec;
}

