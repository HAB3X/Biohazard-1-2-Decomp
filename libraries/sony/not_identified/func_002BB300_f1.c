// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB300_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186EC0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern const int dat_0048BE60[][0x61]; /* each card's header record (its "superblock", 0x184 bytes, read when the card
                                           is plugged in); its first 32 words are the bad block list */

/* Says whether an erase block is on the card's list of up to 32 bad blocks, kept in the card's header. A card's memory
   is wiped in "erase blocks", groups of pages (its smallest pieces) cleared together; a worn-out one is "bad" and is
   not used. Its own name is still its place in memory (Sony's name is not known). In: `i`, the card; `blk`, the block.
   Out: 1 when it is bad, 0 when not.
   Called by func_00186F18.
   Name: from Syphon Filter's decomp.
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
