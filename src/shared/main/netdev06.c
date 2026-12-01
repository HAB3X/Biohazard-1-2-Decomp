/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/netdev06.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
extern u8 MyDialType;
extern s16 Ppp_dial_param;

// src: MH1 0x00238010
int _reset_dialtype(void) {
    if (MyDialType == 1) {
        if (Ppp_dial_param == 1) {
            Ppp_dial_param = 0;
            return 0;
        }
    } else if (Ppp_dial_param == 0) {
        Ppp_dial_param = 1;
        return 0;
    }
    return -1;
}
