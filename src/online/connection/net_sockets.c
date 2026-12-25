/* BOTH GAMES | online > connection > net_sockets.c */
/* BSD-style htons and inet_aton for the network code.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_sockets.c.
   Games: Both games.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"
#include "capcom/net_sockets.h"
#include "capcom/libkernl_2.h"


/* sceNetGlueHtons: turns a two-byte number round for the network (the internet's standard "htons"). The web-page code
   uses it for the server's port number when it opens a connection (open_connection). A two-byte number is kept as two
   bytes: the high byte holds the 256s, the low byte the rest. The network sends the high byte first; the PlayStation 2
   keeps the low byte first. In: host16, the number; only its low two bytes count. Out: the two bytes in the other
   order.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308DE0
// src: MH1-SYM 0x00236B00
s32 sceNetGlueHtons(s32 host16) {
    s32 val;

    val = host16 & 0xFFFF;
    return (((val << 8) & 0xFF00) | ((val >> 8) & 0xFF)) & 0xFFFF;
}

/* sceNetGlueInetAton: turns an internet address written as text ("192.168.0.1") into the four-byte number the network
   code uses (the internet's standard "inet_aton"). In: str, the text; out, where to put the number. Out: 1 when the
   text was an address, 0 when not (the number is then 0). No call to it was found in either game; it is part of the set
   of calls Sony's web library expects.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308E00
// src: MH1-SYM 0x00236B20
s32 sceNetGlueInetAton(char *str, s32 *out) {
    *out = ipaddr_from_string((s8 *)str);
    return *out != 0;
}
