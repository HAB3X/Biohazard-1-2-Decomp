/* BOTH GAMES | online > connection > cpinet_startup.c */
/* CpInet (the network library) start-up: clears the interface state and binds the AVE RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet01.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "online_connection_decls.h"
#include "cpinet_startup_decls.h"


/* CpInetInitialize: gets the network layer ready before the console goes online (CpInet: network layer). It forgets any
   earlier change of network device, marks the connection as down with its problem checks on, and links the game to the
   network program on the console's second processor. Out: always 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235260
int CpInetInitialize(void) {
    Inet_device_change_flag[0] = 0;
    Inet_device_change_num[0] = 0;
    Inet_interface_status[0] = NET_IF_DOWN;
    Inet_interface_problem_disable[0] = 0;
    Ave_SifBindRpc();
    return 0;
}
