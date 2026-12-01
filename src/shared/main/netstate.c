#include "common.h"

/* Network connection state. */

extern s32 Inet_interface_status[];    /* 3: connected (in a structure not mapped yet) */

// src: MH1 0x00235330
s32 CpInetTcpConnected(void) {
    return Inet_interface_status[0] == 3;
}
