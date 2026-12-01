// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_104070.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define sceDmaSendI func_00103490
typedef struct { volatile int chcr; int p0[3]; volatile unsigned int madr; int p1[3]; volatile unsigned int qwc; int p2[3]; volatile unsigned int tadr; } DmaChan;
extern void WaitDma(DmaChan *);
extern unsigned int CheckAddress(void *);

void sceDmaSend(DmaChan *d, void *tag);


/* merge_units: end func_00104070 */

/* merge_units: begin func_001040D8 */
void sceDmaSendN(DmaChan *d, void *addr, int qwc);


/* merge_units: end func_001040D8 */

/* merge_units: begin func_00104150 */
// src: SYPHON src/lib/libgraph/libgraph_104070.c sceDmaSendI
void sceDmaSendI(DmaChan *d, void *addr, int qwc) {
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

void sceDmaRecv(DmaChan41C8 *d);
#undef WaitDma /* merge_units */

void sceDmaRecvN(DmaChan *d, void *addr, int qwc);

void sceDmaRecvI(DmaChan *d, void *addr, int qwc);

