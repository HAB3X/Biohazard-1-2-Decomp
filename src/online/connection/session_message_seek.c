/* BOTH GAMES | online > connection > session_message_seek.c */
/* Session messages (CCnNetMsg): skipping ahead in a message.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cnmsg02.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"


/* CCnNetMsg_CnReadSeek: skips part of a network message that is being read. In: m, the message; n, how many bytes to
   skip. The session code (mcsls_recv and the queues it fills) uses it to step over the parts of a received message it
   has dealt with. If fewer than n bytes are left, the message is broken: it reports the game's serious network error
   number 1, which ends the online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002306C0
void CCnNetMsg_CnReadSeek(CCnNetMsg *m, int n) {
    if (m->size < m->rd + n) {
        mcsls_critical_error(1);
    } else {
        m->rd = m->rd + n;
    }
}
