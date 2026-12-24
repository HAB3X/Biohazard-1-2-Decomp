/* BOTH GAMES | online > connection > packet_queue_session.c */
/* Online packet queue: the send buffer, the session's start and end, and the per-frame poll.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng06.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"

int CngNetAQSessionWait();




void CngExitSession(CNGP2P *p);

/* CngNetAQSendBuffReset: empties the store of data waiting to be sent to the other players, ready for the next
   frame's data. If the command store's position was never set, it is put at the start too. In: q, the online game's
   notes.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED30
void CngNetAQSendBuffReset(CNGAQ *q) {
    if (q->cmdNext == 0) {
        q->cmdNext = q->cmdBuf;
    }
    q->scur = q->sbuf;
}

/* CngNetAQSessionInit_online: in-game network library, net online packet queue session set up online.
   Starts the online game's session (CngSessionStart_online).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED60
void CngNetAQSessionInit_online(CNGAQ *q) {
    CngSessionStart_online(&q->p2p);
}

/* CngNetAQSessionExit: in-game network library, net online packet queue session exit.
   Leaves the session (CngExitSession, which does nothing in File 1).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED70
void CngNetAQSessionExit(CNGAQ *q) {
    CngExitSession(&q->p2p);
}

/* CngNetAQSessionExit_online: in-game network library, net online packet queue session exit online.
   Leaves the online session and switches the online library off.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED80
void CngNetAQSessionExit_online(CNGAQ *q) {
    CngExitSession_online(&q->p2p);
}

/* CngNetAQSessionWait: in-game network library, net online packet queue session wait.
   Says whether the online game's session is up and running. Out: 1 when running (state 3); 0
   when not.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED90
int CngNetAQSessionWait(CNGAQ *q) {
    /* match: the same goto as CngNetAQPoll below; a plain if/return folds into xori/sltiu */
    if (CngSessionStatGet(&q->p2p) != 3) {
        goto stopped;
    }
    return 1;
stopped:
    return 0;
}

/* CngNetAQSessionCheck: in-game network library, net online packet queue session check.
   The same question as CngNetAQSessionWait, under another name.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022EDD0
int CngNetAQSessionCheck(CNGAQ *q) {
    return CngNetAQSessionWait(q);
}

/* CngNetAQPoll: in-game network library, net online packet queue poll.
   Does one frame's work of the online game's session and counts the frame. Out: 1 while the session is
   running; 0 when it has stopped.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022EDE0
int CngNetAQPoll(CNGAQ *q) {
    CngNetMcsP2PPoll(&q->p2p);
    q->dropPolls++;
    /* match: the goto gives the original's branch over `return 1`; a plain if/return folds into xori/sltiu */
    if (CngSessionStatGet(&q->p2p) != 3) {
        goto stopped;
    }
    return 1;
stopped:
    return 0;
}
