/* Network connection state. */
#include "common.h"

extern s32 Inet_interface_status[];    /* 3: connected (in a structure not mapped yet) */

/* Tells whether the network interface is up. */
// src: MH1 0x00235330
s32 CpInetTcpConnected(void) {
    return Inet_interface_status[0] == 3;
}
