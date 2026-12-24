/* BOTH GAMES | online > connection > netstate.c */
/* Whether the console is on the network.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/net_state.h"
#include "netstate_decls.h"

/* CpInetTcpConnected: network layer, TCP connected.
   Says whether the console is connected to the network right now. Out: 1 when connected, 0 when
   not. The game's main loop asks it every frame, and the online screens before they send anything.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235330
s32 CpInetTcpConnected(void) {
    return Inet_interface_status[0] == NET_IF_CONNECTED;
}
