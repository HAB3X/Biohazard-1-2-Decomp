// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB3B0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186F70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int a; int b; int c; } G; /* a: bytes in a page; b: pages in an erase block; c: pages on the card */
extern int D_0026D5C0[]; /* the memory the pages are read into */
extern int _sceMcCoreReadPage2(int, int *, int, int, int);

/* Looks over a card for erase blocks that are not blank, from the second on, and lists up to 32 of them. A card's
   memory is wiped in "erase blocks", groups of pages (its smallest pieces) cleared together; a worn-out one is "bad"
   and is not used. A blank block reads as all ones: every word -1 (0xFFFFFFFF). Its own name is still its place in
   memory (Sony's name is not known). Formatting uses the list as the card's bad blocks. In: `idx`, the card; `g`, its
   measurements; `out`, where the list goes. Out: 1, or 0 when a read failed.
   No C file in the tree calls it.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00186F70.c func_00186F70
int func_00186F70(int idx, G *g, int *out) {
    int *buf = D_0026D5C0;
    int cnt = 0;
    int k;
    /* How many erase-blocks the card has. */
    int n = g->c / g->b;
    /* For each block: read its pages two at a time and look for any value other than all ones. A block with something
       in it goes on the list. Stop at 32. */
    for (k = 1; k < n; k++) {
        int j;
        int found;
        int base;
        if (cnt >= 32) return 1;
        found = 0;
        base = k * g->b;
        /* Two pages at a time: twice the page size in bytes, which is half the page size in four-byte numbers. */
        for (j = 0; j < g->b; j += 2) {
            unsigned int m;
            if (!_sceMcCoreReadPage2(idx, buf, base + j, 2, 0)) return 0;
            for (m = 0; m < g->a / 2; m++) {
                if (buf[m] != -1) {
                    found++;
                    break;
                }
            }
        }
        if (found > 0) {
            *out++ = k;
            cnt++;
        }
    }
    return 1;
}
