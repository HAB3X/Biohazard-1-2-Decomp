// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_001049E0.gcc.c */
/* Sony's DMA library (libdma): waiting for a channel to finish.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libdma_2.h"

void WaitDma(sceDmaChan *chan);

/* Waits for a fast memory copy ("DMA", direct memory access: the hardware copying data by itself while the program goes
   on) on a channel to end, or checks whether it has. A "channel" is one of the hardware's ten copy lines (to the
   graphics chip, the sound chip and so on). The game waits before it reuses memory a copy is still reading. The body is
   Sony's sceDmaSync. In: `chan`, the channel; `mode`, 1 to check, anything else to wait; `timeout` is not used. Out:
   when checking, 1 while it still runs; otherwise 0.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc.c sceDmaSync
int sceDmaSync(sceDmaChan *chan, int mode, int timeout) {
    if (mode == 1) {
        return chan->chcr.f.STR; /* the channel's "running" switch (STR, start) */
    }
    WaitDma(chan);
    return 0;
}
