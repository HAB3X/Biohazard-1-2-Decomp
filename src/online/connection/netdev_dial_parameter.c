/* BOTH GAMES | online > connection > netdev_dial_parameter.c */
/* Network devices: flips the PPP dial parameter when the dial type asks for the other one.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev06.c. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"
#include "online_connection_decls.h"
#include "netdev_dial_parameter_decls.h"


/* Switches to the other dial type after a failed attempt; returns 0 when it did, -1 once both have been tried.
   Both games. */
// src: MH1 0x00238010
int _reset_dialtype(void) {
    if (MyDialType == 1) {
        if (Ppp_dial_param.flag == 1) {
            Ppp_dial_param.flag = 0;
            return 0;
        }
    } else if (Ppp_dial_param.flag == 0) {
        Ppp_dial_param.flag = 1;
        return 0;
    }
    return -1;
}
