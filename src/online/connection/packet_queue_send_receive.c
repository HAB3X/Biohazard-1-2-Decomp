/* BOTH GAMES | online > connection > packet_queue_send_receive.c */
/* The online game's packet queue (the code that bundles the game's messages to the other players' consoles into
   packets, blocks of data sent over the network, and takes theirs in): sending and receiving through the session (the
   link between the players' consoles), its buffers (memory set aside for the data) and its settings.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/cng08.c.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "capcom/aqcmd.h"
#include "online_connection_decls.h"
#include "packet_queue_send_receive_decls.h"



void *memset(void *, int, int);





void CngNetAQImageTrans(CNGAQ *q);





/* CngNetAQPacketSend: Cng stands for in-game network library, AQ for online packet queue.
   Builds the queued commands into one packet. Mode 0 only builds it into the outgoing message and empties the queue;
   mode 1 also sends it, and only while the session has room to send (traffic level below 2), which also restarts the
   drop count. Answers 1 when a packet was built, 0 when there was nothing to build or no room. The online game's send
   code (func_00822760) runs it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022EE40
int CngNetAQPacketSend(CNGAQ *q, u8 mode) {
    int ret = 0;

    /* Mode 0: build only. */
    if ((mode & 0xFF) == 0) {
        if (CngNetAQPacketMake(q) != 0) {
            CngNetAQImageTrans(q);
            CngNetAQSendBuffReset(q);
            ret = 1;
        }
    } else if ((CngGetTrafficLevel(&q->p2p) & 0xFF) < 2) {
        /* Mode 1: when the line is not busy, build and send. */
        q->dropPolls = 0;
        if (CngNetAQPacketMake(q) != 0) {
            CngNetAQImageTrans(q);
            CngSendMsg(&q->p2p, 0, &q->txm);
            CngNetAQSendBuffReset(q);
            ret = 1;
        }
    }
    return ret;
}

/* Copies the packet just built (the send buffer, up to its end) into the outgoing message.
   Runs each time an online game packet is sent (CngNetAQPacketSend).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022EEF0
void CngNetAQImageTrans(CNGAQ *q) {
    u8 *img = q->sbuf;

    CngNet_MSG_Clear(&q->txm);
    CngNet_MSG_Write(&q->txm, img, (int)q->scur - (int)q->sbuf);
}

/* CngNetAQPacketReceive: Cng stands for in-game network library, AQ for online packet queue.
   Receives one message from the session and answers what came: 0 nothing; 1 game data (added to the receive message); 4
   a player left (their id kept in dropUserId); 0x80 nothing new, but part of the last message is still unread; 0x40, in
   place of any of these, when the session has failed or too many polls passed without a send (the link counts as
   dropped). The online game's receive code (receive_session_packets) runs it each frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022EF40
int CngNetAQPacketReceive(CNGAQ *q) {
    u8 id;
    int ret = 0;

    /* What the session got: 0x20 a failure, 1 game data, 4 a player left. */
    switch (CngRecvMsg(&q->p2p, &id, &q->rxm)) {
    case 0x20:
        ret = 0x40;
        break;
    case 1:
        ret = 1;
        break;
    case 4:
        ret = 4;
        q->dropUserId = id;
        break;
    }
    /* Nothing new, but unread data left. */
    if (ret == 0 && CngNet_MSG_GetReadSize(q) != 0) {
        ret = 0x80;
    }
    /* Too long without a send: the link counts as dropped. */
    if (q->dropPolls > q->drop) {
        q->dropPolls = 0;
        ret = 0x40;
    }
    return ret;
}

/* CngNetAQDataSearch: Cng stands for in-game network library, AQ for online packet queue.
   Answers where the unread part of the receive message starts, or 0 when it is all read.
   Runs each time online game packets are read (receive_session_packets).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F010
u8 *CngNetAQDataSearch(CNGAQ *q) {
    if (q->rxm.rd < q->rxm.wr) {
        return q->rxm.base + q->rxm.rd;
    }
    return 0;
}

/* Reads one received command from the queue's message into list b of w when mode's top bit is set, else list a.
   CngNetAQdataToObj does the work; this only swaps the first two arguments. Answers what it answers (1 stored, 0 full).
   Runs for each command received in an online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F040
int CngNetAQDataTrans2Work(CNGAQ *q, AQUNIT *w, u8 mode) {
    return CngNetAQdataToObj(w, q, mode);
}

/* Moves the unread bytes of a receive message to the start of its buffer, making room for the next message.
   Runs each time online game packets are read.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F050
void CngReceiveBuffAdjust(CNGMSG *m) {
    int n = CngNet_MSG_GetReadSize(m);
    u8 *b = m->base;

    memmove(b, b + m->rd, n);
    CngNet_MSG_ReadTop(m);
    m->wr = n;
}

/* CngNetAQIsHost: Cng stands for in-game network library, AQ for online packet queue.
   Answers whether this console hosts the online game (CngIsHost).
   Called during an online game when the code needs to know who hosts it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F0A0
s8 CngNetAQIsHost(CNGAQ *q) {
    return CngIsHost(&q->p2p);
}

/* CngNetAQConnectIdGet: Cng stands for in-game network library, AQ for online packet queue.
   Answers this console's number in the session (CngGetConnectID).
   Called during an online game when the code needs this console's number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F0B0
int CngNetAQConnectIdGet(CNGAQ *q) {
    return CngGetConnectID(&q->p2p) & 0xFF;
}

/* CngNetAQJoinNumGet: Cng stands for in-game network library, AQ for online packet queue, Num for count.
   Answers how many players have joined the session.
   Called during an online game when the code counts the players.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F0D0
u8 CngNetAQJoinNumGet(CNGAQ *q) {
    return *CngGetSessionInfo(&q->p2p);
}

/* Answers how much room is left in the buffer of commands to send, from 0 (full) to 5 (empty). The online game's frame
   code checks it before adding commands.
   Called every frame of an online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F0F0
u8 CngNetAQBuffCheck(CNGAQ *q) {
    int v = (q->cmdBuf + q->cmdSize - q->cmdNext) * 5;

    return v / q->cmdSize;
}

/* Sets up the buffer of commands to send (size bytes at buf, each command esize bytes) and clears it. Runs as the
   online game starts (func_00821B50).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F130
void CngNetAQBuffInit(CNGAQ *q, u8 *buf, int size, u8 esize) {
    q->cmdBuf = buf;
    q->cmdNext = buf;
    q->cmdSize = size;
    q->esize = esize;
    memset(q->cmdBuf, 0, q->cmdSize);
}

/* Sets up the send buffer (size bytes at buf, where packets are built) and clears it. Runs as the online game starts.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F160
void CngNetAQSendBuffInit(CNGAQ *q, u8 *buf, int size) {
    q->sbuf = buf;
    q->scur = buf;
    q->ssize = size;
    memset(q->sbuf, 0, q->ssize);
}

/* CngNetAQHostIPSet: Cng stands for in-game network library, AQ for online packet queue.
   Sets the host's address (its IP, as text) to connect to, when one is given. Runs as the online game starts.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F180
void CngNetAQHostIPSet(CNGAQ *q, char *ip) {
    if (ip != 0) {
        CngHostIPSet(&q->p2p, ip);
    }
}

/* CngNetAQDropOutSet: Cng stands for in-game network library, AQ for online packet queue.
   Sets how many polls may pass without a send before CngNetAQPacketReceive reports the link as dropped (n), and
   restarts that count. Runs as the online game starts. Only a send made while the line is free (CngNetAQPacketSend in
   mode 1) restarts it later; receiving does not.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F1B0
void CngNetAQDropOutSet(CNGAQ *q, int n) {
    q->drop = n;
    q->dropPolls = 0;
}

/* CngNetAQNetTimeGet: Cng stands for in-game network library, AQ for online packet queue.
   Answers the session's clock in milliseconds (its seconds times 1,000). The online game's frame code reads it.
   Called every frame of an online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F1C0
f32 CngNetAQNetTimeGet(CNGAQ *q) {
    return 1000.0f * CngSessionTimeGet(&q->p2p);
}

/* CngNetAQDisconnectUserIDGet: Cng stands for in-game network library, AQ for online packet queue.
   Answers the id of the player who last left the session. The receive code reads it when a player leaves.
   Called when a player leaves an online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F1F0
u8 CngNetAQDisconnectUserIDGet(CNGAQ *q) {
    return q->dropUserId;
}
