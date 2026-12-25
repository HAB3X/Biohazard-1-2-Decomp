/* BOTH GAMES | online > connection > message_buffer_big_endian.c */
/* Message buffers: reading a big-endian halfword.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg03.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"



/* CngNet_MSGBOB_ReadU16: reads the next two-byte number from a network message ("BOB": byte order big, the
   network's order). A two-byte number is two bytes: the high byte holds the 256s, the low byte the rest. The
   network sends the high byte first and the PlayStation 2 wants the low byte first, so the two bytes are swapped. In:
   m, the message. Out: the number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   CCnNetMsgBob_CnReadU16 calls it when the game checks an online session message.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C9B0
u16 CngNet_MSGBOB_ReadU16(CNGMSG *m) {
    u16 v;

    CngNet_MSG_Read(m, (u8 *)&v, 2);
    v = CngNetSwapByteU16(v);
    return v;
}
