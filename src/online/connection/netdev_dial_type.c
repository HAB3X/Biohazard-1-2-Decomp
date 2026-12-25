/* BOTH GAMES | online > connection > netdev_dial_type.c */
/* Network devices: takes the dial type from the PPP dial parameter.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev10.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"
#include "online_connection_decls.h"
#include "netdev_dial_type_decls.h"


/* _decide_dialtype: remembers which way of dialling worked. A telephone modem can dial by tones or by pulses; once a
   call has gone through, the way that was used is kept (MyDialType) for the next call. Out: always 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00238060
int _decide_dialtype(void) {
    MyDialType = Ppp_dial_param.flag;
    return 0;
}
