// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma_104070.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_104070.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct { volatile int chcr; int p0[3]; volatile unsigned int madr; int p1[3]; volatile unsigned int qwc; int p2[3]; volatile unsigned int tadr; } DmaChan;

extern void WaitDma(DmaChan *);

extern unsigned int CheckAddress(void *);

/* Starts a fast memory copy to a chip in "chain" form: the data carries tags, each saying how much to send and where
   the next piece is. This is how every frame's drawing commands reach the graphics chip.
   In: `d`, the channel; `tag`, the first tag.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104070.c sceDmaSend
void sceDmaSend(DmaChan *d, void *tag)  {
    /* Turn the address into the hardware's form, wait for the channel to be free, then set the address and start. */
    unsigned int a = CheckAddress(tag);
    int c;
    WaitDma(d);
    if (d->tadr != 0xFFFFFFFF) d->tadr = a;
    c = d->chcr;
    d->qwc = 0;
    /* Control value: form 1 (chain: the data carries tags saying what to copy next), "from memory" switch on (bit 0,
       one on-off value in the number), start switch on (bit 8). */
    d->chcr = (c & ~0xC) | 0x105;
}

/* Starts a fast memory copy of one plain block to a chip. CRI's movie player uses it (MWSPR_RestoreSprMem). In: `d`,
   the channel; `addr`, the block; `qwc`, its size in 16-byte units.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104070.c sceDmaSendN
void sceDmaSendN(DmaChan *d, void *addr, int qwc)  {
    /* Turn the address into the hardware's form, wait for the channel to be free, then set the address and size and
       start. */
    unsigned int a = CheckAddress(addr);
    int c;
    WaitDma(d);
    if (d->madr != 0xFFFFFFFF) d->madr = a;
    c = d->chcr;
    d->qwc = qwc;
    /* Control value: form 0 (one plain block), "from memory" switch on (bit 0), start switch on (bit 8). */
    d->chcr = (c & ~0xC) | 0x101;
}

/* Starts a fast memory copy to a chip in "interleave" form, where the data is sent in stripes with gaps between. In:
   `d`, the channel; `addr`, the block; `qwc`, its size in 16-byte units. No code in the game calls it; it comes with
   the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in libdma_104070_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104070.c sceDmaSendI
void sceDmaSendI(DmaChan *d, void *addr, int qwc)  {
    /* Turn the address into the hardware's form, wait for the channel to be free, then set the address and size and
       start. */
    unsigned int a = CheckAddress(addr);
    int c;
    WaitDma(d);
    if (d->madr != 0xFFFFFFFF) d->madr = a;
    c = d->chcr;
    d->qwc = qwc;
    /* Control value: form 2 (interleaved: pieces with gaps between them), "from memory" switch on (bit 0, one on-off
       value in the number), start switch on (bit 8). */
    d->chcr = (c & ~0xC) | 0x109;
}

typedef struct { volatile int chcr; int p0[3]; volatile unsigned int madr; int p1[3]; volatile unsigned int qwc; } DmaChan41C8;

#if 0 /* merge_units */

extern void WaitDma(DmaChan41C8 *);

#endif /* merge_units */
#define WaitDma(a0) (WaitDma((DmaChan *)(a0))) /* merge_units */
#undef WaitDma /* merge_units */
