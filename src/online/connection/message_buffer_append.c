/* BOTH GAMES | online > connection > message_buffer_append.c */
/* Message buffers: appending bytes.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsgx01.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "netwk_lobby_screens.h"
#include "online_connection_decls.h"



/* CngNet_MSG_Write: adds bytes to the end of a network message that is being built (CngNet: in-game network library).
   In: m, the message; src, the bytes; n, how many. If they do not fit in the message's memory, it reports error 4,
   which ends the online game, and adds nothing.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Every message the online game builds goes through it, each time a value is added.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022C760
void CngNet_MSG_Write(CNGMSG *m, u8 *src, int n) {
    int wr = m->wr;

    if (wr + n > m->cap) {
        mcsls_critical_error(4);
    } else {
        memcpy(m->base + wr, src, n);
        m->wr = m->wr + n;
    }
}
