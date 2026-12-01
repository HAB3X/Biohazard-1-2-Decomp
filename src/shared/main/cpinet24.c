/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cpinet24.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"
extern u8 InetSys[0x40];
int InetConnectAllCore();


// src: MH1 0x00237EF0
void InetConnectAll(void) {
    InetConnectAllCore(&InetSys[1], &InetSys[2], &InetSys[3], &InetSys[4], &InetSys[6], &InetSys[8], &InetSys[10], &InetSys[15]);
}
