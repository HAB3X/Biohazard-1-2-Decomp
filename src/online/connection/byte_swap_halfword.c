/* BOTH GAMES | online > connection > byte_swap_halfword.c */
/* Byte-swapping a halfword for the network.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg04.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "online_connection_decls.h"


/* CngNetSwapByteU16: turns a two-byte number round. A two-byte number is two bytes: the high byte holds the 256s,
   the low byte the rest. The PlayStation 2 stores the low byte first; the network sends the high byte first. Every
   two-byte number sent or received goes through this. In: v, the number.
   Out: the same two bytes in the other order.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022CB50
u16 CngNetSwapByteU16(u16 v) {
    u16 b = v;

    swapb((u8 *)&b, 2);
    return b;
}
