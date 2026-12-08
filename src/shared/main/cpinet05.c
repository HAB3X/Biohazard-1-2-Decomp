/* CpInet: marks the PPP interface as coming up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cpinet05.c. */
#include "mh1/types.h"

extern s32 Inet_interface_status[4];

extern s32 Inet_interface_problem_status[4];

extern s8 Initialized_flags[16];

/* Marks the PPP interface as up (status 3). */
// src: MH1 0x00236110
int CpInetPppIfUp(void) {
    Inet_interface_problem_status[0] = 0;
    Inet_interface_status[0] = 3;
    Initialized_flags[3] = 1;
    return 0;
}
