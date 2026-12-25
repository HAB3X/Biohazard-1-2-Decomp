// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > obj_001049E0.gcc_f2.c */
/* Sony's DMA library (libdma): sceDmaSync.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libdma_2.h"

void WaitDma(void);

/* Checks whether a channel's copy is still running, or waits. In: `chan`, the channel; `mode`, 1 to check, any other
   to wait; `timeout` is not used. Out: when checking, 1 while the copy is still running; otherwise 0. The wait names
   no channel, but `chan` is still in the place WaitDma takes its input from, so the machine code waits on `chan`.
   Games: File 2 only.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc.c func_00104A60
int sceDmaSync(sceDmaChan *chan, int mode, int timeout) {
    int running;
    if (mode == 1) {
        running = (chan->chcr.word >> 8) & 1;
    } else {
        /* match: (for programmers) called without the channel; passing it on gives longer code. */
        WaitDma();
        running = 0;
    }
    return running;
}
