/* BOTH GAMES | online > connection > mcs_session_drop.c */
/* mcs session: telling the others a player dropped, and the critical error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/mcsls_t03.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "collection_f2.h"
#include "online_connection_decls.h"


/* mcsls_syssend_command_drop2: tells this console's own game that a player has dropped out of the online game.

   It writes a small system message into the list of messages received, as if it had come over the network: which
   player dropped and which player is the host (the console in charge) from now on. In: dropped and master, the two
   player numbers.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   mcsls_recv and mcsls_app_que_recv_rot call it when a player drops out or goes silent.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00232A90
void mcsls_syssend_command_drop2(int dropped, int master) {
    CCnNetMsg_CnWriteU16(&app_recv_que, (MCSLS_TAG_SYSTEM << 12) | 3);
    CCnNetMsg_CnWriteU8(&app_recv_que, 1);
    CCnNetMsg_CnWriteU8(&app_recv_que, dropped);
    CCnNetMsg_CnWriteU8(&app_recv_que, master);
}

/* mcsls_get_error_code: gives the number of the error that ended the online game, for the error screen and the game's
   report to the lobby (record_battle_result) (mcsls: keeping online players in step). A serious ("critical") error is
   given as its number plus 100; otherwise the ordinary error number. The file is in both games, but File 2's build has
   no such function: its report reads get_session_status_code instead.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: MH1 0x00232B00
int mcsls_get_error_code(void) {
    if (mcsls_w.crit != 0) {
        return mcsls_w.crit + 100;
    }
    return mcsls_w.code;
}

/* mcsls_critical_error: records a serious error that ends the online game, such as a broken message (mcsls: keeping
   online players in step). In: code, which error. It puts the session in its error state with error kind 6, the kind
   only this function sets (the others: 2 a failed send or receive, 4 a stall or failed link, 5 a bad message size),
   and keeps code so File 1's error report can give it as code + 100.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   The message readers and writers call it when a message is broken or too big, and the session's poll when the
   link fails.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00232B50
void mcsls_critical_error(int code) {
    mcsls_set_error(6, code, 0);
    mcsls_w.crit = code;
}

/* CCnNetMsg_CnShareMSGDAT: copies a message list's 20-byte notes (where it is and how far it has been read), not the
   messages themselves. In: dst, the copy; src, the original.
   Name: worked out from what it does.
   CCnNetMsg_Construct uses it, each time a message is read ahead.
   Games: Both games.
   Versions: Japanese. */
void CCnNetMsg_CnShareMSGDAT(void *dst, void *src) {
    memcpy(dst, src, 0x14);
}

/* CCnNetMsg_Construct: makes a second set of notes for a message list, so a reader can look ahead without moving the
   original's place (CCnNetMsg: in-game network message). In: dst, the copy; src, the original.
   Name: worked out from what it does.
   mcsls_recv and mcsls_app_que_send call it for each message they read or send.
   Games: Both games.
   Versions: Japanese. */
void CCnNetMsg_Construct(void *dst, void *src) {
    CCnNetMsg_CnShareMSGDAT(dst, src);
}
