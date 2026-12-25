/* BOTH GAMES | online > connection > online_library_start_stop.c */
/* Online library start and stop, and the message buffer's set-up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg01.c.
   Games: Both games.
   Versions: Japanese. */

#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"




void CngNet_MSG_Clear(CNGMSG *m);

/* CnInetNetworkCleanup_online: switches the game's online library off, as play leaves online (CnInet: in-game network).
   If it was on, it is marked off, its state goes to 5 ("stopped"), and the network program is told.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C6A0
void CnInetNetworkCleanup_online(void) {
    if (cng_net_lib_w.on != 0) {
        cng_net_lib_w.on = 0;
        cng_net_lib_w.state = 5;
        CnInetNetworkAveTcpEnvSet(5);
    }
}

/* CnInetNetworkStatusCheck: asks how the online connection is doing (CnInet: in-game network). Out: -1 when the online
   library is off; otherwise the network program's state number (2 is "connected and ready", 4 an error), which is also
   kept.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C6E0
int CnInetNetworkStatusCheck(void) {
    if (cng_net_lib_w.on == 0) {
        return -1;
    }
    cng_net_lib_w.state = CnInetNetworkAveTcpPoll();
    return cng_net_lib_w.state;
}

/* CngNet_MSG_Init: gets a network message ready: points it at the memory it will be built in and empties it (CngNet:
   in-game network library). In: m, the message; buf, the memory; cap, how many bytes it holds.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C730
void CngNet_MSG_Init(CNGMSG *m, u8 *buf, int cap) {
    m->base = buf;
    m->cap = cap;
    CngNet_MSG_Clear(m);
}

/* CngNet_MSG_Clear: empties a network message: nothing written, nothing read (CngNet: in-game network library). It also
   clears the message's first byte (x00), whose use is not known yet.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C740
void CngNet_MSG_Clear(CNGMSG *m) {
    m->wr = 0;
    m->rd = 0;
    m->x00 = 0;
}

/* CngNet_MSG_GetReadSize: says how many bytes of a network message have been written but not yet read (CngNet: in-game
   network library).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C750
int CngNet_MSG_GetReadSize(CNGMSG *m) {
    return m->wr - m->rd;
}
