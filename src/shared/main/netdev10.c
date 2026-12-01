/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/netdev10.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"
extern s8 MyDialType;
extern s16 Ppp_dial_param;


// src: MH1 0x00238060
int _decide_dialtype(void) {
    MyDialType = Ppp_dial_param;
    return 0;
}
