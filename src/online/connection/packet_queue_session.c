/* BOTH GAMES | online > connection > packet_queue_session.c */
/* The online game's message queue ("packet queue": a packet is one message over the network): emptying the store
   of data waiting to go out, starting and ending the session (the link between the players' consoles during a
   game), and the work done on it every frame.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng06.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "online_connection_decls.h"

int CngNetAQSessionWait();

void CngExitSession(CNGP2P *p);

/* CngNetAQSendBuffReset: empties the store of data waiting to be sent to the other players, ready for the next frame's
   data. Runs as the session is set up and after each packet is built (CngNetAQPacketSend). If the place where the next
   command goes in the command store is not set yet (0), it is set to the store's start too. In: q, the online game's
   notes.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED30
void CngNetAQSendBuffReset(CNGAQ *q) {
    if (q->cmdNext == 0) {
        q->cmdNext = q->cmdBuf;
    }
    q->scur = q->sbuf;
}

/* CngNetAQSessionInit_online: starts the online game's session, the link between the players' consoles (Cng: Capcom's
   online library; AQ: the message queue between consoles). Runs as an online game starts (start_online_session).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED60
void CngNetAQSessionInit_online(CNGAQ *q) {
    CngSessionStart_online(&q->p2p);
}

/* CngNetAQSessionExit: leaves the game's session (Cng: Capcom's online library; AQ: the message queue between
   consoles). Runs as an online game ends (func_008229C0). The function it calls (CngExitSession) does nothing in File
   1.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED70
void CngNetAQSessionExit(CNGAQ *q) {
    CngExitSession(&q->p2p);
}

/* CngNetAQSessionExit_online: leaves the online game's session and switches off the code that runs it (Cng: Capcom's
   online library; AQ: the message queue between consoles). Runs as the players leave online play
   (leave_online_session).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED80
void CngNetAQSessionExit_online(CNGAQ *q) {
    CngExitSession_online(&q->p2p);
}

/* CngNetAQSessionWait: asks whether the online game's session is up and running; it does not wait, despite its name
   (Cng: Capcom's online library; AQ: the message queue between consoles). Out: 1 when running (session state 3); 0 when
   not.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022ED90
int CngNetAQSessionWait(CNGAQ *q) {
    /* Running (state 3): answer 1; anything else: answer 0.
       Code note: written with a jump (goto), as in CngNetAQPoll below, to rebuild the original's code. */
    if (CngSessionStatGet(&q->p2p) != 3) {
        goto stopped;
    }
    return 1;
stopped:
    return 0;
}

/* CngNetAQSessionCheck: Cng stands for in-game network library, AQ for online packet queue.
   CngNetAQSessionCheck: asks the same question as CngNetAQSessionWait (is the session running?) and gives the same
   answer (Cng: Capcom's online library; AQ: the message queue between consoles). The online game asks it each frame,
   while it waits for the session to come up (poll_session_up).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022EDD0
int CngNetAQSessionCheck(CNGAQ *q) {
    return CngNetAQSessionWait(q);
}

/* CngNetAQPoll: Cng stands for in-game network library, AQ for online packet queue.
   CngNetAQPoll (Cng: Capcom's online library; AQ: the message queue between consoles; Poll: a regular check). Does one
   frame's work of the online game's session, and adds one to the count of checks since our data last went out
   (dropPolls). Sending sets that count back to 0; when it passes the limit (drop), the next receive reports the session
   as broken (CngNetAQPacketReceive). Runs each frame of an online game (func_00821D60), and while a file loads, once
   for each new v-blank count (func_00822180). Out: 1 while the session is running; 0 when it has stopped.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022EDE0
int CngNetAQPoll(CNGAQ *q) {
    CngNetMcsP2PPoll(&q->p2p);
    q->dropPolls++;
    /* Running (state 3): answer 1; anything else: answer 0.
       Code note: written with a jump (goto) to rebuild the original's code. */
    if (CngSessionStatGet(&q->p2p) != 3) {
        goto stopped;
    }
    return 1;
stopped:
    return 0;
}
