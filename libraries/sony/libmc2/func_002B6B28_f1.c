// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B6B28_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6B28.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
extern MC2Cache D_00268048[];
extern int scale_libmc2_cluster_write_to_pages(int, void *, int, int);

/* Writes back to the card the piece of the card's "which block follows which" table that is held in memory, if it was
   changed. (A card stores a file as a chain of blocks, called clusters; this table records each chain.) In: `idx`, the
   card. Out: 1 when written or nothing needed writing, 0 when the write failed.
   The card code calls it before it reads or changes another piece of that table, and at the end of the jobs that change
   files (creating, writing, deleting).
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6B28.c _sceMcFatFlushFatCache
int _sceMcFatFlushFatCache(int idx) {
    if (D_00268048[idx].f800 > 0 && D_00268048[idx].f894 == 1) {
        if (!scale_libmc2_cluster_write_to_pages(idx, D_00268048[idx].buf2, D_00268048[idx].f800, 1)) return 0;
    }
    D_00268048[idx].f894 = 0;
    return 1;
}
