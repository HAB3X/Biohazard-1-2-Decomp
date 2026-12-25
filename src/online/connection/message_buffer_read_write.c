/* BOTH GAMES | online > connection > message_buffer_read_write.c */
/* Message buffers: reading and writing bytes, halfwords and words.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg02.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "netwk_lobby_screens.h"
#include "online_connection_decls.h"




/* CngNet_MSG_Read: reads the next bytes from a network message (CngNet: in-game network library). In: m, the message;
   dst, where to put them; n, how many. If fewer than n are left, the message is broken: it reports a serious error,
   which ends the online game (the bytes are still copied). The error's number is 4 in File 1 and 3 in File 2.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C7D0
void CngNet_MSG_Read(CNGMSG *m, u8 *dst, int n) {
    if (m->wr < m->rd + n) {
#ifdef VERSION_F2
        mcsls_critical_error(3);
#else
        mcsls_critical_error(4);
#endif
    }
    memcpy(dst, m->base + m->rd, n);
    m->rd = m->rd + n;
}

/* CngNet_MSG_ReadTop: goes back to the start of a network message, so it can be read again from the beginning (CngNet:
   in-game network library).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C850
void CngNet_MSG_ReadTop(CNGMSG *m) {
    m->rd = 0;
}

/* CngNet_MSG_WriteU8: adds a one-byte number to a network message being built. In: m, the message; v, the number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C860
void CngNet_MSG_WriteU8(CNGMSG *m, u8 v) {
    u8 b = v;

    CngNet_MSG_Write(m, &b, 1);
}

/* CngNet_MSG_ReadU8: reads the next one-byte number from a network message.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C890
u8 CngNet_MSG_ReadU8(CNGMSG *m) {
    u8 b;

    CngNet_MSG_Read(m, &b, 1);
    return b;
}

/* CngNet_MSG_ReadU32: reads the next four-byte number from a network message, bytes in the PlayStation 2's own
   order.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C8C0
u32 CngNet_MSG_ReadU32(CNGMSG *m) {
    u32 v;

    CngNet_MSG_Read(m, (u8 *)&v, 4);
    return v;
}

/* CngNet_MSG_WriteU16: adds a two-byte number to a network message being built, bytes in the PlayStation 2's own
   order.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C8F0
void CngNet_MSG_WriteU16(CNGMSG *m, u16 v) {
    u16 b = v;

    CngNet_MSG_Write(m, (u8 *)&b, 2);
}

/* CngNet_MSG_ReadU16: reads the next two-byte number from a network message, bytes in the PlayStation 2's own order.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C920
u16 CngNet_MSG_ReadU16(CNGMSG *m) {
    u16 v;

    CngNet_MSG_Read(m, (u8 *)&v, 2);
    return v;
}
