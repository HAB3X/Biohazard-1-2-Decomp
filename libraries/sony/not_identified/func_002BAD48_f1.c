// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BAD48_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/flush_libmc2_cluster_cache.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int a; int b; int pad; int c; int d[0x800]; } R;
extern R D_00269580[];
extern int scale_libmc2_cluster_write_to_pages(int, int *, int, int);

/* Writes out the blocks waiting in a card's "waiting to be written" store, if any, and marks the store empty (also
   when the write fails). In: `i`, the card. Out: 1 when nothing was waiting; otherwise the write's result.
   Called by func_00185AD0, func_00186288, _sceMcFatRename and _sceMcpWriteUserClustOnCache, after the card
   library changes a memory card.
   Name: worked out from what it does.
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
