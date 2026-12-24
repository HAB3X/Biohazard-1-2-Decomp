// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B6BB0_f1.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002B6BB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define D_00512C88 D_00268048
#define func_002B6A00 lookup_libmc2_allocation_word
#define func_002BACB8 scale_libmc2_cluster_read_to_pages
#define func_002BAD00 scale_libmc2_cluster_write_to_pages
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
extern MC2Cache D_00512C88[];
extern int func_002B6A00(int, int, int *);
/* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the compiler must see a body for this function to give the game's code; a plain prototype does not.
   The section is discarded at link, and the game's own _sceMcFatFlushFatCache is the one called. */
int __attribute__((weak, section(".discard.stub"))) _sceMcFatFlushFatCache(int idx) { return 0; }
extern int func_002BAD00(int, void *, int, int);
extern int func_002BACB8(int, void *, int, int);

/* Reads one entry of the card's "which block follows which" table. The table is read from the card a piece at a time,
   and the last piece is kept in memory.
   In: `idx`, the card; `n`, the entry; `err`, where to put an error code (0 for none). Out: the entry's value.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6BB0.c _sceMcFatReadFatData
int _sceMcFatReadFatData(int idx, int n, int *err) {
    /* Step 1. Which piece of the table holds this entry, and where in the piece. */
    int lo = n % 256;
    int sec = func_002B6A00(idx, n, err);
    if (*err) return 0;
    /* Step 2. If a different piece is in memory, write that one back if it was changed, then read the right one from
       the card. A failed read or write gives error 0x8101006F. */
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
    /* Step 3. Take the entry from the piece in memory. */
    sec = D_00512C88[idx].buf2[lo];
    *err = 0;
    return sec;
}
