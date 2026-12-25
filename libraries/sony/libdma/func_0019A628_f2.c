// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_0019A628_f2.c */
/* Sony's DMA library (libdma): sceDmaReset.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libdma_2.h"
#define D_CTRL (*(volatile int *)0x1000E000)
#define D_STAT (*(volatile int *)0x1000E010)

extern sceDmaChan *dch[10];
extern int isclr[10];

void memclr(void *p, int n);
int sceDmaPutEnv(sceDmaEnv *env);

/* Resets the fast memory copiers. DMA is the console's fast memory copier: hardware that moves blocks of data to or
   from a chip while the processor gets on with other work. It has ten channels, one copying line for each chip it
   serves. The game's start-up calls sceDmaReset once (init_iop_and_graphics_hardware, init_boot_graphics_and_image).
   In: `mode`, 1 to switch the copiers on afterwards. Out: 1 when they were switched on before, 0 when not.
   Name: Sony's, from Pro Evolution Soccer 6's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c func_0019A628
int sceDmaReset(int mode) {
    sceDmaEnv env;
    int old;
    int i;

    /* Step 1. Remember whether the copiers were on. */
    old = D_CTRL & 1;
    /* Step 2. Clear the settings of each channel that the library's list `isclr` marks for clearing. */
    for (i = 0; i < 10; i++) {
        if (isclr[i] != 0) {
            sceDmaChan *ch = dch[i];
            ch->chcr.word = 0;
            ch->tadr = 0;
            ch->madr = 0;
            ch->as1 = 0;
            ch->as0 = 0;
            ch->sadr = 0;
        }
    }

    /* Step 3. Clear every "copy finished" mark and switch off their signals. */
    D_STAT = 0xFF1F;
    *(int *)&D_STAT = D_STAT & 0xFF1F0000; /* match: this one write is not volatile */
    /* Step 4. Load a blank set of general settings. */
    memclr(&env, sizeof(env));
    sceDmaPutEnv(&env);
    /* Step 5. Switch the copiers on if asked. */
    if (mode == 1) {
        D_CTRL = D_CTRL | 1;
    }
    return old;
}
