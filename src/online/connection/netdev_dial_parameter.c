/* BOTH GAMES | online > connection > netdev_dial_parameter.c */
/* Network devices: flips the PPP dial parameter when the dial type asks for the other one.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev06.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"
#include "online_connection_decls.h"
#include "netdev_dial_parameter_decls.h"


/* _reset_dialtype: after a telephone modem call has failed, switches to the other way of dialling (tones or pulses)
   for one more try. MyDialType is the way the player chose; Ppp_dial_param.flag is the way in use. The ways are
   numbered as in Sony's network settings (dialing_type): 0 tones, 1 pulses. Out: 0 when it
   switched; -1 when the other way has already been tried, so there is nothing left to try.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00238010
int _reset_dialtype(void) {
    /* The player chose way 1 and way 1 is in use: switch to way 0. */
    if (MyDialType == 1) {
        if (Ppp_dial_param.flag == 1) {
            Ppp_dial_param.flag = 0;
            return 0;
        }
    /* The player chose way 0 and way 0 is in use: switch to way 1. */
    } else if (Ppp_dial_param.flag == 0) {
        Ppp_dial_param.flag = 1;
        return 0;
    }
    /* The other way is already in use: both have been tried. */
    return -1;
}
