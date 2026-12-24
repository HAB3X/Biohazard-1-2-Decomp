// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_001049E0.gcc.c */
/* Sony's DMA library (libdma): waiting for a channel to finish.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_00104338 WaitDma
#define func_00104A60 sceDmaSync
#include "sdk/libdma_2.h"

void func_00104338(sceDmaChan *chan);

/* Waits for a fast memory copy (DMA) on a channel to end, or checks whether it has. The body is Sony's sceDmaSync. In:
   `chan`, the channel; `mode`, 1 to check, anything else to wait; `timeout` is not used. Out: when checking, 1 while
   it still runs; otherwise 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc.c func_00104A60
int func_00104A60(sceDmaChan *chan, int mode, int timeout) {
    if (mode == 1) {
        return chan->chcr.f.STR;
    }
    func_00104338(chan);
    return 0;
}
