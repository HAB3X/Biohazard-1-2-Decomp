// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > libdma_104070_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_104070.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct { volatile int chcr; int p0[3]; volatile unsigned int madr; int p1[3]; volatile unsigned int qwc; int p2[3]; volatile unsigned int tadr; } DmaChan;

extern void WaitDma(DmaChan *);

extern unsigned int CheckAddress(void *);

/* Starts a fast memory copy to a chip in "interleave" form, where the data is sent in stripes with gaps between. In:
   `d`, the channel; `addr`, the block; `qwc`, its size in 16-byte units.
   Games: File 2 only.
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
    /* Control word: mode 2 (interleaved: pieces with gaps between them), from memory (bit 0), start (bit 8). */
    d->chcr = (c & ~0xC) | 0x109;
}
