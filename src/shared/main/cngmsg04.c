/* Byte-swapping a halfword for the network.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cngmsg04.c. */
#include "mh1/types.h"

void swapb(u8 *buf, int n);

/* Returns a 16-bit value with its two bytes swapped. */
// src: MH1 0x0022CB50
u16 CngNetSwapByteU16(u16 v) {
    u16 b = v;

    swapb((u8 *)&b, 2);
    return b;
}
