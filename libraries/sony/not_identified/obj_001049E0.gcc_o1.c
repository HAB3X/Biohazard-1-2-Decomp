// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_001049E0.gcc_o1.c */
/* Sony's DMA library (libdma): waiting for a channel to reach an address.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libdma_2.h"

void WatchDma(sceDmaChan *chan, unsigned int addr, int timeout);

/* Waits until a fast memory copy ("DMA": the hardware copying data by itself) has moved past a place in memory, or
   checks whether it has, so the game can refill the part already copied. The body is Sony's sceDmaWatch. In: `chan`,
   the channel; `addr`; `mode`, 1 to check, anything else to wait; `timeout`, passed on to WatchDma, which keeps waiting
   however long it takes. Out: when checking, 1 while the copy is still before the address; otherwise 0.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc_o1.c sceDmaWatch
int sceDmaWatch(sceDmaChan *chan, unsigned int addr, int mode, int timeout) {
    if (mode == 1) {
        return chan->madr < addr; /* madr: the place in memory the copy has reached */
    }
    WatchDma(chan, addr, timeout);
    return 0;
}
