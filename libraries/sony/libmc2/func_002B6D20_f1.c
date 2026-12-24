// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B6D20_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6D20.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern int _sceMcFatReadFatData(int idx, int n, int *err);

/* Gives the block that follows a given block in a file's chain on the card. In: `idx`, the card; `cl`, the block;
   `err`, where to put an error code. Out: the next block. A block marked "free" should never be in a chain, so that
   gives error 0x81019002.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6D20.c _sceMcFatGetNextClust
int _sceMcFatGetNextClust(int idx, int cl, int *err) {
    int next = _sceMcFatReadFatData(idx, cl, err);
    if (next == 0x7FFFFFFF) {
        *err = 0x81019002;
    }
    return next;
}
