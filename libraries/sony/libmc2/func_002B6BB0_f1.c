// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B6BB0_f1.c */
/* From Syphon Filter: The Omega Strain's decomp (zm2283145/syphon-filter-omega-strain-decomp, used with the author's permission): src/lib/func_002B6BB0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
extern MC2Cache D_00268048[];
extern int lookup_libmc2_allocation_word(int, int, int *);
/* A stand-in that does nothing and never reaches the game. The real _sceMcFatFlushFatCache (func_002B6B28_f1.c)
   writes back the changed piece of the card's block table; this empty copy is only here because the C below must see
   a body for it to rebuild the game's code. The build throws this copy away, and the game calls the real one.
   Name: Sony's, from Viewtiful Joe's symbol list (the real function's name).
   Games: File 1 only.
   Versions: Japanese. */
int __attribute__((weak, section(".discard.stub"))) _sceMcFatFlushFatCache(int idx) { return 0; }
extern int scale_libmc2_cluster_write_to_pages(int, void *, int, int);
extern int scale_libmc2_cluster_read_to_pages(int, void *, int, int);

/* Reads one entry of the card's "which block follows which" table. The table is read from the card a piece at a time,
   and the last piece is kept in memory.
   In: `idx`, the card; `n`, the entry; `err`, where to put an error code (0 for none). Out: the entry's value.
   The card code calls it whenever it follows a file's chain of blocks or looks for free blocks.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6BB0.c _sceMcFatReadFatData
int _sceMcFatReadFatData(int idx, int n, int *err) {
    /* Step 1. Which piece of the table holds this entry, and where in the piece. */
    int lo = n % 256;
    int sec = lookup_libmc2_allocation_word(idx, n, err);
    if (*err) return 0;
    /* Step 2. If a different piece is in memory, write that one back if it was changed, then read the right one from
       the card. A failed read or write gives error 0x8101006F. */
    if (D_00268048[idx].f800 != sec) {
        if (!_sceMcFatFlushFatCache(idx)) {
            *err = 0x8101006F;
            return 0;
        }
        if (D_00268048[idx].f800 > 0 && D_00268048[idx].f894 == 1) {
            if (!scale_libmc2_cluster_write_to_pages(idx, D_00268048[idx].buf2, sec, 1)) {
                *err = 0x8101006F;
                return 0;
            }
        }
        if (!scale_libmc2_cluster_read_to_pages(idx, D_00268048[idx].buf2, sec, 1)) {
            *err = 0x8101006F;
            return 0;
        }
        D_00268048[idx].f800 = sec;
    }
    /* Step 3. Take the entry from the piece in memory. */
    sec = D_00268048[idx].buf2[lo];
    *err = 0;
    return sec;
}
