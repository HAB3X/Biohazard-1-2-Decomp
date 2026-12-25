/* BOTH GAMES | online > connection > session_message_write.c */
/* Online play: adding data to a message before it is sent to the other players. One function, which hands the work
   straight on to the message's own writer. Part of the main program.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/scene.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "cngnet.h"
#include "online_connection_decls.h"


/* CCnNetMsg_CnWrite: adds data to the end of a message. In online play the consoles tell each other what happens by
   sending messages; a message is filled piece by piece before it goes out. `m` is the message, `src` is where the
   data to add is, and `n` is how many bytes of it. Nothing comes out.
   The function only passes the three on to CngNet_MSG_Write, which does the work. Capcom's code has many such
   pass-on functions (the name is theirs); nothing shows why this one exists.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00327810
// src: MH1-SYM 0x002305D0
void CCnNetMsg_CnWrite(CNGMSG *m, u8 *src, s32 n) {
    CngNet_MSG_Write(m, src, n);
}
