// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B7260_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B7260.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
extern int _sceMcFatGetNextClust(int ctx, int id, int* status);

/* Counts how many blocks a file's chain has. In: `ctx`, the card; `id`, the chain's first block. Out: the count (0 for
   a file with no block); 0x81019002 when the chain is broken; another error code from the card.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B7260.c _fat_chain_trace
int _fat_chain_trace(int ctx, int id) {
    int status; int depth = 1; int cl; int more;
    if (id == -1) return 0;
    cl = id;
    /* Follow the chain. The end mark finishes the count. A link without its "in use" bit is damage. */
    for (;;) {
        cl = _sceMcFatGetNextClust(ctx, cl, &status);
        if (status) return status;
        if (cl == -1) return depth;
        if (!(cl & 0x80000000)) break;
        cl &= 0x7FFFFFFF;
        depth++;
    }
    return 0x81019002;
}
