/* Network devices: flips the PPP dial parameter when the dial type asks for the other one.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/netdev06.c. */
#include "mh1/types.h"

extern u8 MyDialType;

extern s16 Ppp_dial_param;

/* Switches between the two dial types after a failed attempt; returns 0 when it changed one. */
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
