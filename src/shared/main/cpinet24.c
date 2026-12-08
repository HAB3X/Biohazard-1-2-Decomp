/* CpInet: connects with the stored connection settings.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cpinet24.c. */
#include "mh1/types.h"

extern u8 InetSys[0x40];

int InetConnectAllCore();

/* Runs the whole network connection routine over the connection state fields. */
// src: MH1 0x00237EF0
void InetConnectAll(void) {
    InetConnectAllCore(&InetSys[1], &InetSys[2], &InetSys[3], &InetSys[4], &InetSys[6], &InetSys[8], &InetSys[10],
                       &InetSys[15]);
}
