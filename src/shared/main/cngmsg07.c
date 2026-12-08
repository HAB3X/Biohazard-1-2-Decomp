/* Reversing a buffer's bytes (byte order).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cngmsg07.c. */
#include "mh1/types.h"

/* Reverses the order of n bytes in a buffer. */
// src: MH1 0x0022C9E0
void swapb(u8 *buf, int n) {
    int i = 0;
    int h;
    u8 t;
    for (; i < (n / 2); i++) {
        t = buf[i];
        buf[i] = buf[(n - 1) - i];
        buf[(n - 1) - i] = t;
    }
}
