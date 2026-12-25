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
   CngNetAQPacketSend (Cng: Capcom's online library; AQ: the message queue between consoles). Builds the queued commands
   into one packet (a block of data sent over the network in one go). Mode 0 only builds it into the outgoing message
   and empties the queue; mode 1 also sends it, and only while the session has room to send (CngGetTrafficLevel answers
   1, "room"; 3 is "hold back"), which also restarts the count that spots a dropped link. Answers 1 when a packet was
   built, 0 when there was nothing to build or no room. The online game's send step (func_00822760, which sends what the
   frame collected) runs it.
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

/* Copies the packet just built (the bytes in the send buffer, the memory where packets are put together) into the
   outgoing message. "Image" in the name: it copies the packet's image, byte for byte. Runs each time an online game
   packet is sent (CngNetAQPacketSend).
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
   CngNetAQPacketReceive (Cng: Capcom's online library; AQ: the message queue between consoles). Receives one message
   from the session and answers what came: 0 nothing; 1 game data (added to the receive message); 4 a player left (their
   id kept in dropUserId); 128 (0x80) nothing new, but part of the last message is still unread; 64 (0x40), in place of
   any of these, when the session has failed or too many session checks (CngNetAQPoll calls) passed without a send (the
   link counts as dropped). The online game's receive code (receive_session_packets) runs it each frame.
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
   CngNetAQDataSearch (Cng: Capcom's online library; AQ: the message queue between consoles). Answers the place in
   memory where the unread part of the receive message starts (so the caller can read it there), or 0 when it is all
   read. Runs each time online game packets are read (receive_session_packets).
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

/* Reads one received command from the queue's message into the second list of received commands when mode has its top
   mark set (0x80), else the first. CngNetAQdataToObj does the work; this only passes the queue's message on to it in
   its order of inputs. Answers what it answers (1 stored, 0 full). Runs for each command received in an online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F040
int CngNetAQDataTrans2Work(CNGAQ *q, AQUNIT *w, u8 mode) {
    return CngNetAQdataToObj(w, q, mode);
}

/* Moves the unread bytes of a receive message to the start of its buffer (the memory the message is kept in), making
   room for the next message. Runs each time online game packets are read.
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
   CngNetAQIsHost (Cng: Capcom's online library; AQ: the message queue between consoles). Answers whether this console
   hosts the online game (CngIsHost): the host's console decides things for everyone, such as the clock the others keep
   in step with. Called during an online game when the code needs to know who hosts it.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F0A0
s8 CngNetAQIsHost(CNGAQ *q) {
    return CngIsHost(&q->p2p);
}

/* CngNetAQConnectIdGet: Cng stands for in-game network library, AQ for online packet queue.
   CngNetAQConnectIdGet (Cng: Capcom's online library; AQ: the message queue between consoles). Answers this console's
   number in the session (the online game the players share; CngGetConnectID). Called during an online game when the
   code needs this console's number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F0B0
int CngNetAQConnectIdGet(CNGAQ *q) {
    return CngGetConnectID(&q->p2p) & 0xFF;
}

/* CngNetAQJoinNumGet: Cng stands for in-game network library, AQ for online packet queue, Num for count.
   CngNetAQJoinNumGet (Cng: Capcom's online library; AQ: the message queue between consoles). Answers how many players
   have joined the session. Called during an online game when the code counts the players.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F0D0
u8 CngNetAQJoinNumGet(CNGAQ *q) {
    return *CngGetSessionInfo(&q->p2p);
}

/* Answers how much room is left in the store of commands waiting to be sent, from 0 (full) to 5 (empty). The online
   game's frame code checks it before adding commands. Called every frame of an online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F0F0
u8 CngNetAQBuffCheck(CNGAQ *q) {
    int v = (q->cmdBuf + q->cmdSize - q->cmdNext) * 5;

    return v / q->cmdSize;
}

/* Sets up the store of commands waiting to be sent (size bytes at buf, each command esize bytes) and clears it. Runs as
   the online game's session is set up (func_00821B50).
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

/* Sets up the send buffer (size bytes at buf: the memory where packets are put together) and clears it. Runs as the
   online game's session is set up.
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
   CngNetAQHostIPSet (Cng: Capcom's online library; AQ: the message queue between consoles). Sets the host's address
   (its IP address, the console's number address on the internet, written as text) to connect to, when one is given.
   Runs as the online game's session is set up.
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
   CngNetAQDropOutSet (Cng: Capcom's online library; AQ: the message queue between consoles). Sets how many session
   checks (calls of CngNetAQPoll, the online game's regular look at its link) may pass without a send before
   CngNetAQPacketReceive reports the link as dropped (n), and restarts that count. Runs as the online game starts. Only
   a send made while the line is free (CngNetAQPacketSend in mode 1) restarts it later; receiving does not.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F1B0
void CngNetAQDropOutSet(CNGAQ *q, int n) {
    q->drop = n;
    q->dropPolls = 0;
}

/* CngNetAQNetTimeGet: Cng stands for in-game network library, AQ for online packet queue.
   CngNetAQNetTimeGet (Cng: Capcom's online library; AQ: the message queue between consoles). Answers the session's
   clock in milliseconds (its seconds times 1,000). The online game's frame code reads it. Called every frame of an
   online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F1C0
f32 CngNetAQNetTimeGet(CNGAQ *q) {
    return 1000.0f * CngSessionTimeGet(&q->p2p);
}

/* CngNetAQDisconnectUserIDGet: Cng stands for in-game network library, AQ for online packet queue.
   CngNetAQDisconnectUserIDGet (Cng: Capcom's online library; AQ: the message queue between consoles). Answers the id of
   the player who last left the session. The receive code reads it when a player leaves. Called when a player leaves an
   online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022F1F0
u8 CngNetAQDisconnectUserIDGet(CNGAQ *q) {
    return q->dropUserId;
}
