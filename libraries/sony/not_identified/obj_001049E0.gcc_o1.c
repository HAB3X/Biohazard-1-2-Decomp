// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_001049E0.gcc_o1.c */
/* Sony's DMA library (libdma): waiting for a channel to reach an address.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001043A8 WatchDma
#define func_00104A98 sceDmaWatch
#include "sdk/libdma_2.h"

void func_001043A8(sceDmaChan *chan, unsigned int addr, int timeout);

/* Waits until a fast memory copy (DMA) has moved past an address, or checks whether it has. The body is Sony's
   sceDmaWatch. In: `chan`, the channel; `addr`; `mode`, 1 to check, anything else to wait; `timeout`, how many looks
   before giving up. Out: when checking, 1 while the copy is still before the address; otherwise 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc_o1.c func_00104A98
int func_00104A98(sceDmaChan *chan, unsigned int addr, int mode, int timeout) {
    if (mode == 1) {
        return chan->madr < addr;
    }
    func_001043A8(chan, addr, timeout);
    return 0;
}
