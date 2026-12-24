// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma_104070.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_104070.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

typedef struct { volatile int chcr; int p0[3]; volatile unsigned int madr; int p1[3]; volatile unsigned int qwc; int p2[3]; volatile unsigned int tadr; } DmaChan;

extern void WaitDma(DmaChan *);

extern unsigned int CheckAddress(void *);

/* Starts a DMA copy that follows a list of tagged blocks ("chain mode"): each block's tag says how much to send and
   where the next block is. This is how each frame's drawing commands reach the graphics chip. In: `d`, the channel;
   `tag`, the first tag. It waits for the channel's last copy to end first.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104070.c sceDmaSend
void sceDmaSend(DmaChan *d, void *tag)  {
    unsigned int a = CheckAddress(tag);
    int c;
    WaitDma(d);
    if (d->tadr != 0xFFFFFFFF) d->tadr = a;
    c = d->chcr;
    d->qwc = 0;
    d->chcr = (c & ~0xC) | 0x105;
}

/* merge_units: end func_00104070 */

/* merge_units: begin func_001040D8
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104070.c sceDmaSendN
void sceDmaSendN(DmaChan *d, void *addr, int qwc)  {
    unsigned int a = CheckAddress(addr);
    int c;
    WaitDma(d);
    if (d->madr != 0xFFFFFFFF) d->madr = a;
    c = d->chcr;
    d->qwc = qwc;
    d->chcr = (c & ~0xC) | 0x101;
}

/* merge_units: end func_001040D8 */

/* merge_units: begin func_00104150
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104070.c sceDmaSendI
void sceDmaSendI(DmaChan *d, void *addr, int qwc)  {
    unsigned int a = CheckAddress(addr);
    int c;
    WaitDma(d);
    if (d->madr != 0xFFFFFFFF) d->madr = a;
    c = d->chcr;
    d->qwc = qwc;
    d->chcr = (c & ~0xC) | 0x109;
}

typedef struct { volatile int chcr; int p0[3]; volatile unsigned int madr; int p1[3]; volatile unsigned int qwc; } DmaChan41C8;

#if 0 /* merge_units */

extern void WaitDma(DmaChan41C8 *);

#endif /* merge_units */
#define WaitDma(a0) (WaitDma((DmaChan *)(a0))) /* merge_units */
#undef WaitDma /* merge_units */
