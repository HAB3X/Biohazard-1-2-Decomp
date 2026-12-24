// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > obj_001049E0.gcc_f2.c */
/* Sony's DMA library (libdma): sceDmaSync.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libdma_2.h"

void WaitDma(void);

/* Waits for a channel's copy to end, or checks whether it has. The game uses it to know that a frame's drawing
   commands have all left. In: `chan`, the channel; `mode`, 0 to wait, 1 to check; `timeout` is not used. Out: when
   checking, 1 while the copy is still running; otherwise 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc.c func_00104A60
int sceDmaSync(sceDmaChan *chan, int mode, int timeout) {
    int running;
    if (mode == 1) {
        running = (chan->chcr.word >> 8) & 1;
    } else {
        WaitDma(); /* match: called without the channel; passing it on gives longer code */
        running = 0;
    }
    return running;
}
