/* BOTH GAMES | online > connection > cpinet_ndg_up.c */
/* CpInet: marks the Ethernet (NDG) interface as up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet05.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"
#include "cpinet_ndg_up_decls.h"

/* CpInetNdgIfUp: notes that the network cable connection has come up (CpInet: network layer; Ndg: Ethernet (NDG)). It
   clears any earlier problem, marks the console as connected, and remembers that a connection was made. ("Ndg" is the
   network program's name for the cable, or Ethernet, adaptor.) Out: always 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   The cable connect steps (prot_01, net_connection.c) call it once the cable link and its address are ready.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002364B0 (CpInetNdgIfUp: same body and the same place, between CpInetNdgPolling and CpInetNdgIfDown)
int CpInetNdgIfUp(void) {
    Inet_interface_problem_status[0] = 0;
    Inet_interface_status[0] = NET_IF_CONNECTED;
    Initialized_flags[NET_STARTED_CONNECTED] = 1;
    return 0;
}
