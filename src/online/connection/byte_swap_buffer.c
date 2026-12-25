/* BOTH GAMES | online > connection > byte_swap_buffer.c */
/* Reversing a buffer's bytes (byte order).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg07.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"

/* swapb: turns a run of bytes back to front (the first byte becomes the last). The PlayStation 2 and the network
   keep the bytes of a number in opposite orders, so numbers are turned round as they are sent and received. In: buf,
   the bytes; n, how many. It swaps the first with the last, the second with the one before last, and so on to the
   middle.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C9E0
void swapb(u8 *buf, int n) {
    int i = 0;
    u8 t;
    for (; i < (n / 2); i++) {
        t = buf[i];
        buf[i] = buf[(n - 1) - i];
        buf[(n - 1) - i] = t;
    }
}
