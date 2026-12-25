// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_0019AAD0_f2.c */
/* Sony's DMA library (libdma): sceDmaRecvN.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/ntgui2eu/sdk/libusbkb/func_0019AAD0.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct {
    volatile int chcr;
    int p0[3];
    volatile unsigned int madr;
    int p1[3];
    volatile unsigned int qwc;
    int p2[3];
    volatile unsigned int tadr;
} DmaChan;

void WaitDma(DmaChan *d);
unsigned int CheckAddress(void *addr);

/* Starts a fast memory copy of one plain block from a chip into memory, after waiting for the channel's last copy to
   end. In: `d`, the channel; `addr`, where to put the data; `qwc`, its size in 16-byte units.
   CRI's movie player (MWSPR_SaveSprMem) and the screen-picture saver (IntGsStoreImageHandler) use it.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019AAD0.c func_0019AAD0
void sceDmaRecvN(DmaChan *d, void *addr, int qwc) {
    /* Step 1. Turn the address into the form the hardware wants. */
    unsigned int madr = CheckAddress(addr);
    int chcr;

    /* Step 2. Wait for the channel to be free. */
    WaitDma(d);
    /* Step 3. Set the address and size, choose the plain form and the "into memory" direction, and start. */
    if (d->madr != 0xFFFFFFFF) {
        d->madr = madr;
    }
    chcr = d->chcr;
    d->qwc = qwc;
    chcr &= ~0xC;
    chcr &= ~1;
    chcr |= 0x100;
    d->chcr = chcr;
}
