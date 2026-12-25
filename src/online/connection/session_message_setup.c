/* BOTH GAMES | online > connection > session_message_setup.c */
/* Messages between the consoles in an online game: getting an empty message ready. From Monster Hunter 2's decomp
   (mh2-decomp, CC0): src/sub_main/scene.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "cngnet.h"
#include "online_connection_decls.h"


/* tmplCCnNetMsg_CnClear: gets a network message ready to be written. A message is a run of bytes built up piece by
   piece before it is sent. This points the message at the memory it will be built in and marks it empty. In: m, the
   message; buf, the memory; cap, how many bytes the memory holds. Runs as the session sets up its messages and queues
   (mcsls_init, CnInetMcsInitialize). "tmpl" in the name is Capcom's; it may stand for "template".
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00328920
void tmplCCnNetMsg_CnClear(CNGMSG *m, u8 *buf, s32 cap) {
    CngNet_MSG_Init(m, buf, cap);
    CngNet_MSG_Clear(m);
}
