// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002BB188_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB188.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* The blocks waiting to be written (flush_libmc2_cluster_cache writes them): `a`, the first one's place on the card;
   `c`, how many; `d`, their bytes, 1,024 each. */
typedef struct { int a; int b; int s; int c; char d[0x2000]; } R;
/* The card's header record; `base` is where the files' blocks start on the card. */
typedef struct { char pad0[0x2A]; unsigned short m; unsigned short n; char pad2E[6]; int base; char pad38[0x14C]; } Info;
extern R D_00278800[];
extern Info D_00216018[];
extern void *memcpy(void *, const void *, unsigned int);
extern int func_00186DC8(int, char *, int, int); /* reads blocks from the card */

/* Reads one block (1,024 bytes) of a file area from a memory card: from the copy held in memory when the block is among
   those waiting to be written, otherwise from the card. A block's place on the card is its number plus the header's
   `base`, where the file area starts. In: `i`, the card slot; `dst`, where to put it; `blk`, the block. Out: 1, or the
   card read's result. Its own name is still its place in memory.
   Called by func_00187390, for each block the card library reads.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00187250.c func_00187250
int func_00187250(int i, char *dst, int blk) {
    Info *p = &D_00216018[i];
    int sec = blk + p->base;
    if (sec >= D_00278800[i].a && sec < D_00278800[i].a + D_00278800[i].c) {
        memcpy(dst, D_00278800[i].d + (sec - D_00278800[i].a) * 0x400, 0x400);
        return 1;
    }
    return func_00186DC8(i, dst, sec, 1);
}
