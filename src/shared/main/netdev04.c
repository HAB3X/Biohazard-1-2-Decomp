/* Network devices: moves the PPP recognition setting to the next one to try.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/netdev04.c. */
#include "mh1/types.h"

extern u8 PppRecognize;

extern s16 Ppp_connection_param[8];

/* Steps the PPP connection parameter to its next value (1 to 3 to 2) when connecting fails. */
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
