/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/netdev04.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
extern u8 PppRecognize;
extern s16 Ppp_connection_param[8];

// src: MH1 0x00238070
int _reset_recognize(void) {
    switch (Ppp_connection_param[0]) {
    case 1:
        Ppp_connection_param[0] = 3;
        break;
    case 3:
        Ppp_connection_param[0] = 2;
        break;
    case 2:
        Ppp_connection_param[0] = 0;
        break;
    case 0:
        Ppp_connection_param[0] = 1;
        break;
    }
    return -(PppRecognize == Ppp_connection_param[0]);
}
