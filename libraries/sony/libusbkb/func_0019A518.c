// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_0019A518.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A518.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct {
    unsigned int DIR : 1;
    unsigned int p0 : 1;
    unsigned int MOD : 2;
    unsigned int ASP : 2;
    unsigned int TTE : 1;
    unsigned int TIE : 1;
    unsigned int STR : 1;
} tD_CHCR;
typedef union {
    tD_CHCR f;
    unsigned int word;
} uD_CHCR;
typedef struct {
    uD_CHCR chcr;
    unsigned int p0[3];
    unsigned int madr;
    unsigned int p1[3];
    unsigned int qwc;
    unsigned int p2[3];
    unsigned int tadr;
    unsigned int p3[3];
    unsigned int as0;
    unsigned int p4[3];
    unsigned int as1;
    unsigned int p5[11];
    unsigned int sadr;
} sceDmaChan;
extern void scePrintf(const char *format, ...);
extern unsigned int sceDmaPause(sceDmaChan *d);


extern char D_00219378[];

/* Waits until a fast memory copy (DMA: the console's copy hardware, which moves data while the processor does other
   work; each of its copy lanes is a "channel") has moved past a given address. It never gives up: once it has looked
   `limit` times it prints "libdma: sync timeout" for developers (D_00219378 holds that text) and pauses the
   channel, and it goes on doing so on every later look while it keeps waiting. The body is Sony's sceDmaSyncN.
   In: `d`, the channel; `addr`, the address; `limit`, how many looks before the warning (0 gives 0x1000000, about
   16.8 million). Sony's copy-unit code calls it (libdma). Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/WatchDma.c WatchDma
void WatchDma(sceDmaChan *d, unsigned int addr, int limit) {
    int n = (limit) ? (limit) : (0x1000000);
    while ((*((volatile unsigned int *)(&d->madr))) < addr) {
        if ((--n) < 0) {
            scePrintf(D_00219378 /* "libdma: sync timeout\n" */);
            sceDmaPause(d);
        }
    }
}
