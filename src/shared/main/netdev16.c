/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/netdev16.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
extern u8 InetSys[0x40];
int InetDisconnectAll();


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
