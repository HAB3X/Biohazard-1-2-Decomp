/* BOTH GAMES | online > connection > online_library_start.c */
/* Starting the online library.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg06.c.
   Games: Both games.
   Versions: Japanese. */

#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"



/* CnInetNetworkInitialize_online: switches the game's online library on, as play goes online (CnInet: in-game network).
   In the library's notes (cng_net_lib_w) it sets the "on" mark and x02 to 1, puts its state at 2 and x08 at -1, and
   tells the network program which of its set-ups to use (number 2). What x02, x08, state 2 and set-up 2 stand for is
   not known yet; -1 is often "none" in this code.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C670
void CnInetNetworkInitialize_online(void) {
    cng_net_lib_w.x02 = 1;
    cng_net_lib_w.on = 1;
    cng_net_lib_w.state = 2;
    cng_net_lib_w.x08 = -1;
    CnInetNetworkAveTcpEnvSet(2);
}
