// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019AC40.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019AC40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0019AC40 sceDmaPause
#define func_001A4728 DIntr
#define func_001A4778 EIntr

typedef struct DmaChan {
    volatile int chcr;
    int pad0[3];
    int madr;
    int pad1[3];
    int qwc;
    int pad2[3];
    int tadr;
} DmaChan;
extern int func_001A4728(void);
extern int func_001A4778(void);


/* Pauses the copy running on one channel. The hardware needs all copying held for a moment while one channel is
   stopped. The body is Sony's sceDmaPause. In: `ch`, the channel. Out: the channel's control value from before the
   pause.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019AC40.c func_0019AC40
int func_0019AC40(DmaChan *ch) {
    /* Step 1. Interruptions off. */
    int oldi = func_001A4728();
    unsigned int enabler = *((volatile int *)0x1000F520);
    unsigned int chcr;
    /* Step 2. Hold all copying, if it is not held already. */
    if (!(enabler & 0x10000)) {
        *((volatile int *)0x1000F590) = enabler | 0x10000;
    }
    *((volatile int *)0x1000E000);
    /* Step 3. Stop this channel. */
    chcr = ch->chcr;
    ch->chcr = chcr & (~0x100);
    /* Step 4. Put the "hold" switch back as it was, and allow interruptions again. */
    *((volatile int *)0x1000F590) = enabler;
    if (oldi) {
        func_001A4778();
    }
    return chcr;
}
