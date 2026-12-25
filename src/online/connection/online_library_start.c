/* BOTH GAMES | online > connection > online_library_start.c */
/* Starting the online library.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg06.c.
   Games: Both games.
   Versions: Japanese. */

#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"



/* CnInetNetworkInitialize_online: switches the game's online library on (CnInet: Capcom's internet code), as an online
   game's session starts (CngSessionStart_online). In the library's notes (cng_net_lib_w) it sets the "on" mark, puts
   its state at 2 ("connected and ready", the same number CnInetNetworkStatusCheck answers) and sets
   CnInetNetworkAveTcpPoll's next step to 2, "watch the link", skipping its steps 0 and 1. It also sets two notes whose
   use is not known yet: the byte at 0x02 to 1 and the 4-byte number at 0x08 to -1 (-1 is often "none" in this code).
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
