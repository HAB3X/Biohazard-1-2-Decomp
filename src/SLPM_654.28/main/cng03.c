/* File 1: ending the online session before it starts: the empty CngExitSession.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng03.c. */
#include "mh1/types.h"
void CnInetNetworkCleanup_online(void);

// src: MH1 0x0022E430
void CngExitSession() {
    /* empty */
}

void CngExitSession_online(void) {
    CnInetNetworkCleanup_online();
}
