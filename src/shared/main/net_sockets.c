/* BSD-style htons and inet_aton for the network code.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_sockets.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define net_inet_aton sceNetGlueInetAton
#define net_htons sceNetGlueHtons
#define net_inet_addr ipaddr_from_string

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/net_tcp.h"
#include "mh2/ave.h"
#include "mh2/net_sockets.h"
#include "mh2/libkernl.h"
#pragma optimization_level 4

s32 net_inet_addr(s8 *str);

/* htons(): x's low 16 bits with the two bytes swapped. */
// src: MH2 0x00308DE0
// src: MH1-SYM 0x00236B00
s32 net_htons(s32 host16) {
    s32 val;

    val = host16 & 0xFFFF;
    return (((val << 8) & 0xFF00) | ((val >> 8) & 0xFF)) & 0xFFFF;
}

/*
 * inet_aton(): *out = net_inet_addr(str). Returns 1 when that is non-zero, else 0.
 */
// src: MH2 0x00308E00
// src: MH1-SYM 0x00236B20
s32 net_inet_aton(char *str, s32 *out) {
    *out = net_inet_addr((s8 *)str);
    return *out != 0;
}
