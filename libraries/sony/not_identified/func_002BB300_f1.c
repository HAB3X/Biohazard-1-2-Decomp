// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB300_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186EC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern const int dat_0048BE60[][0x61]; /* the bad block list, one superblock (0x184 bytes) after the other */

/* Says whether an erase-block is on the card's list of 32 bad blocks, kept in the card's header. In: `i`, the card;
   `blk`, the block. Out: 1 when it is bad, 0 when not.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00186EC0.c func_00186EC0
int func_00186EC0(int i, int blk) {
    const int *bad = dat_0048BE60[i];
    int k;
    for (k = 0; k < 32; k++) {
        if (bad[k] == blk) {
            return 1;
        }
    }
    return 0;
}
