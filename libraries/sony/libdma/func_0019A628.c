// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > func_0019A628.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct {
    unsigned char mfd;
    unsigned char sts;
    unsigned char std;
    unsigned char rcyc;
    unsigned short cde;
    unsigned short cpc;
    unsigned short sqwc;
    unsigned short tqwc;
    void *rbadr;
    int rbsize;
} DmaEnv;
typedef struct DmaChan {
    volatile int chcr;
    int pad0[3];
    int madr;
    int pad1[3];
    int qwc;
    int pad2[3];
    int tadr;
} DmaChan;
extern void memclr(void *p, int n);
extern DmaChan *dch[10];
extern int isclr[10];
extern int sceDmaPutEnv(DmaEnv *env);


/* Resets the fast memory copiers. DMA is the console's fast memory copier: hardware that moves blocks of data to or
   from a chip while the processor gets on with other work. It has ten channels, one copying line for each chip it
   serves. The game's start-up calls sceDmaReset once (init_iop_and_graphics_hardware, init_boot_graphics_and_image).
   In: `mode`, 1 to switch the copiers on afterwards. Out: 1 when they were switched on before, 0 when not.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/sceDmaReset.c sceDmaReset
int sceDmaReset(int mode) {
    DmaEnv env;
    int old;
    int i;
    /* Step 1. Remember whether the copiers were on. */
    old = (*((volatile int *)0x1000E000)) & 1;
    /* Step 2. Clear the settings of each channel that the library's list `isclr` marks for clearing. */
    for (i = 0; i < 10; i++) {
        if (isclr[i] != 0) {
            int *ch = (int *)dch[i];
            ch[0x00 / 4] = 0;
            ch[0x30 / 4] = 0;
            ch[0x10 / 4] = 0;
            ch[0x50 / 4] = 0;
            ch[0x40 / 4] = 0;
            ch[0x80 / 4] = 0;
        }
    }

    /* Step 3. Clear every "copy finished" mark and switch off their signals. */
    *((volatile int *)0x1000E010) = 0xFF1F;
    *((int *)((volatile int *)0x1000E010)) = (*((volatile int *)0x1000E010)) & 0xFF1F0000;
    /* Step 4. Load a blank set of general settings (the whole 20-byte record set to zero). */
    memclr(&env, 0x14);
    sceDmaPutEnv(&env);
    /* Step 5. Switch the copiers on if asked. */
    if (mode == 1) {
        *((volatile int *)0x1000E000) = (*((volatile int *)0x1000E000)) | 1;
    }
    return old;
}
