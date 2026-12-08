/* Network connection steps: the disconnect step of the connect protocol.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/netdev16.c. */
#include "mh1/types.h"

extern u8 InetSys[0x40];

int InetDisconnectAll();

/* Runs one step of the connection routine. */
// src: MH1 0x002399A0
int prot_02(s8 *a, s8 *b, s8 *c, s16 *d, s16 *e, s16 *f, s16 *g, s8 *h) {
    InetSys[0xD] = (InetSys[0xD] < InetSys[0xC]) ? InetSys[0xD] + 1 : InetSys[0xC];
    switch (*b) {
    case 0:
        *b = *b + 1;
        *c = 0;
        *d = 0;
        return 0;
    case 1:
        if (InetDisconnectAll(c, d) != 0) {
            *a = 0;
            *b = 0;
            *c = 0;
            *d = 0;
            *e = 0;
            *f = 0;
            *g = 0;
            return 4;
        }
        return 0;
    default:
        return 0;
    }
}
