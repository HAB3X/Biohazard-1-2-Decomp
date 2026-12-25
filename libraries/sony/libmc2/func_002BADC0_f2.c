// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BADC0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BADC0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _sceMcpWriteUserClustOnCache func_00186EB8
typedef struct { int a; int b; int s; int c; char d[0x2000]; } R;
typedef struct { char pad0[0x2A]; unsigned short m; unsigned short n; char pad2E[6]; int base; char pad38[0x14C]; } Info;
extern R D_00278800[];
extern Info D_00216018[];
extern void *memcpy(void *, const void *, unsigned int);
extern int func_00186E48(int);

/* Writes one block (cluster) of a file to a memory card, by way of a small store in memory. Writing to a card is slow
   and is done a whole erase-block at a time, so up to eight neighbouring blocks are gathered and written together.
   In: `i`, the card; `src`, the 1,024 bytes; `blk`, which block. Out: 1, or 0 when writing out the store failed.
   The card code's buffered block writer calls it while a save is written.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BADC0.c _sceMcpWriteUserClustOnCache
int _sceMcpWriteUserClustOnCache(int i, char *src, int blk) {
    Info *p = &D_00216018[i];
    int sec = blk + p->base;
    int s = sec * p->m / p->n;
    int r;
    /* The store is empty: start it with this block. */
    if (D_00278800[i].a == -1) {
        D_00278800[i].a = sec;
        D_00278800[i].b = sec;
        D_00278800[i].s = s;
        D_00278800[i].c = 0;
        memcpy(D_00278800[i].d, src, 0x400);
        D_00278800[i].c++;
        return 1;
    }
    /* This block follows straight on from the store's last one, in the same erase-block, and there is room: add it. */
    if (sec == D_00278800[i].b + 1 && D_00278800[i].c < 8 && D_00278800[i].s == s) {
        D_00278800[i].b = sec;
        memcpy(D_00278800[i].d + D_00278800[i].c * 0x400, src, 0x400);
        D_00278800[i].c++;
        return 1;
    }
    /* Otherwise write the store out to the card and start a new one with this block. */
    r = func_00186E48(i);
    D_00278800[i].a = sec;
    D_00278800[i].b = sec;
    D_00278800[i].s = s;
    D_00278800[i].c = 0;
    memcpy(D_00278800[i].d, src, 0x400);
    D_00278800[i].c++;
    return r;
}
