// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BAD48_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/flush_libmc2_cluster_cache.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int a; int b; int pad; int c; int d[0x800]; } R;
extern R D_00269580[];
extern int scale_libmc2_cluster_write_to_pages(int, int *, int, int);

/* Writes out the blocks waiting in a card's "waiting to be written" store, if any, and marks the store empty (also
   when the write fails). In: `i`, the card. Out: 1 when nothing was waiting; otherwise the write's result.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/flush_libmc2_cluster_cache.c flush_libmc2_cluster_cache
int flush_libmc2_cluster_cache(int i) {
    int r;
    if (D_00269580[i].a == -1) return 1;
    r = scale_libmc2_cluster_write_to_pages(i, D_00269580[i].d, D_00269580[i].a, D_00269580[i].c);
    D_00269580[i].a = -1;
    D_00269580[i].c = 0;
    return r;
}
