// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019AAD0.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019AAD0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0019A4A8 WaitDma
#define func_0019A5A0 CheckAddress
#define func_0019AAD0 sceDmaRecvN

typedef struct {
    volatile int chcr;
    int p0[3];
    volatile unsigned int madr;
    int p1[3];
    volatile unsigned int qwc;
    int p2[3];
    volatile unsigned int tadr;
} DmaChan;
extern void func_0019A4A8(DmaChan *);
extern unsigned int func_0019A5A0(void *);


/* Starts a fast memory copy of one plain block, after waiting for the channel's last copy to end. The body is Sony's
   sceDmaRecvN. In: `d`, the channel; `addr`, the block; `qwc`, its size in 16-byte units.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019AAD0.c func_0019AAD0
void func_0019AAD0(DmaChan *d, void *addr, int qwc) {
    /* Step 1. Turn the address into the form the hardware wants. */
    unsigned int a = func_0019A5A0(addr);
    int c;
    /* Step 2. Wait for the channel to be free. */
    func_0019A4A8(d);
    /* Step 3. Set the address and size, choose the plain form and the direction, and start. */
    if (d->madr != 0xFFFFFFFF)
        d->madr = a;
    c = d->chcr;
    d->qwc = qwc;
    c &= ~0xC;
    c &= ~1;
    c |= 0x100;
    d->chcr = c;
}
