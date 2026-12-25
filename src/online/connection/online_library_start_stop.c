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

/* CnInetNetworkCleanup_online: switches the game's online library off as an online game's session ends
   (CngExitSession_online; CnInet: Capcom's internet code). If it was on, it is marked off, its state goes to 5
   ("stopped"), and CnInetNetworkAveTcpPoll's next step is set to 5, its "closed" step, which does nothing.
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

/* CnInetNetworkStatusCheck: CnInet stands for in-game network.
   CnInetNetworkStatusCheck: asks how the online connection is doing (CnInet: Capcom's internet code), by running one
   step of CnInetNetworkAveTcpPoll. Runs every frame of an online game, from CngNetMcsP2PPoll. Out: -1 when the online
   library is off; otherwise the step it is on (2 "connected and ready", 4 an error, 5 closed), which is also kept.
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
   Capcom's online library). In: m, the message; buf, the memory; cap, how many bytes it holds. Runs when an online
   game's session and its packet queue are set up (CngNetMcsP2PInit, CngNetAQInit).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C730
void CngNet_MSG_Init(CNGMSG *m, u8 *buf, int cap) {
    m->base = buf;
    m->cap = cap;
    CngNet_MSG_Clear(m);
}

/* CngNet_MSG_Clear: empties a network message: nothing written, nothing read (CngNet: Capcom's online library). It also
   clears the message's first byte (at 0x00), whose use is not known yet. Runs each time a message is set up, and before
   each new message is built or received in online play.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C740
void CngNet_MSG_Clear(CNGMSG *m) {
    m->wr = 0;
    m->rd = 0;
    m->x00 = 0;
}

/* CngNet_MSG_GetReadSize: says how many bytes of a network message have been written but not yet read (CngNet: Capcom's
   online library). The packet queue uses it to see how much of a received message is left to take in.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C750
int CngNet_MSG_GetReadSize(CNGMSG *m) {
    return m->wr - m->rd;
}
