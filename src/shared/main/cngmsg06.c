/* Starting the online library.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cngmsg06.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define CnInetNetworkAveTcpEnvSet func_001CCA10

#include "mh1/types.h"
#include "cngnet.h"

extern CNGLIB cng_net_lib_w;

int CnInetNetworkAveTcpEnvSet();

/* Switches the online network library on and sets its status to 2. */
// src: MH1 0x0022C670
void CnInetNetworkInitialize_online(void) {
    cng_net_lib_w.x02 = 1;
    cng_net_lib_w.on = 1;
    cng_net_lib_w.state = 2;
    cng_net_lib_w.x08 = -1;
    CnInetNetworkAveTcpEnvSet(2);
}
