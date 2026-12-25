// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > mc2fat_f2.c */
/* main: Sony and C runtime library code (mc2fat).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _sceMcFatGetNextClust func_00182B88
#define _sceMcFatReadFatData func_00182A70

int _sceMcFatReadFatData(int idx, int n, int *err);

/* Gives the block that follows a given block in a file's chain on the card. In: `idx`, the card; `n`, the block;
   `err`, where to put an error code. Out: the next block. A block marked "free" should never be in a chain, so that
   gives error 0x81019002.
   The card code calls it whenever it follows a file's or folder's chain of blocks.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatGetNextClust
int _sceMcFatGetNextClust(int idx, int n, int *err) {
    int v = _sceMcFatReadFatData(idx, n, err);
    if (v == 0x7FFFFFFF) *err = 0x81019002;
    return v;
}
