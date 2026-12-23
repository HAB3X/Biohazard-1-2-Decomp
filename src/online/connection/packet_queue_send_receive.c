/* BOTH GAMES | online > connection > packet_queue_send_receive.c */
/* Online packet queue: sending and receiving packets through the session, and its buffers and settings.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng08.c. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "capcom/aqcmd.h"
#include "online_connection_decls.h"
#include "packet_queue_send_receive_decls.h"



void *memset(void *, int, int);





void CngNetAQImageTrans(CNGAQ *q);





/* CngNetAQPacketSend: in-game network library, net online packet queue packet send.
   Builds the queued data into a packet. Mode 0 only builds it into the outgoing message and empties the queue;
   mode 1 also sends it, and only while the session has room to send (traffic level below 2). Returns 1 when a
   packet was built, 0 when there was nothing to build or no room.
   Both games. */
// src: MH1 0x0022EE40
int CngNetAQPacketSend(CNGAQ *q, u8 mode) {
    int ret = 0;

    if ((mode & 0xFF) == 0) {
        if (CngNetAQPacketMake(q) != 0) {
            CngNetAQImageTrans(q);
            CngNetAQSendBuffReset(q);
            ret = 1;
        }
    } else if ((CngGetTrafficLevel(&q->p2p) & 0xFF) < 2) {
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

/* Copies the queued send data into the outgoing message.
   Both games. */
// src: MH1 0x0022EEF0
void CngNetAQImageTrans(CNGAQ *q) {
    u8 *img = q->sbuf;

    CngNet_MSG_Clear(&q->txm);
    CngNet_MSG_Write(&q->txm, img, (int)q->scur - (int)q->sbuf);
}

/* CngNetAQPacketReceive: in-game network library, net online packet queue packet receive.
   Receives one message and returns a code for what arrived (0 for none). 1: game data was added to the receive
   message. 4: a player left (kept in dropUserId). 0x80: neither, but bytes of that message are still unread. 0x40
   replaces any of these when the session is in error or dropPolls has passed drop.
   Both games. */
// src: MH1 0x0022EF40
int CngNetAQPacketReceive(CNGAQ *q) {
    u8 id;
    int ret = 0;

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
    if (ret == 0 && CngNet_MSG_GetReadSize(q) != 0) {
        ret = 0x80;
    }
    if (q->dropPolls > q->drop) {
        q->dropPolls = 0;
        ret = 0x40;
    }
    return ret;
}

/* CngNetAQDataSearch: in-game network library, net online packet queue data search.
   Returns the unread part of the receive message, or 0 when it is all read.
   Both games. */
// src: MH1 0x0022F010
u8 *CngNetAQDataSearch(CNGAQ *q) {
    if (q->rxm.rd < q->rxm.wr) {
        return q->rxm.base + q->rxm.rd;
    }
    return 0;
}

/* Reads one received command from the queue's message into a free node of one of w's two lists: the top bit of mode
   picks list b, else list a (CngNetAQdataToObj does the work; this only swaps the first two arguments).
   Both games. */
// src: MH1 0x0022F040
int CngNetAQDataTrans2Work(CNGAQ *q, AQUNIT *w, u8 mode) {
    return CngNetAQdataToObj(w, q, mode);
}

/* Moves the unread bytes of a receive message to the start of its buffer.
   Both games. */
// src: MH1 0x0022F050
void CngReceiveBuffAdjust(CNGMSG *m) {
    int n = CngNet_MSG_GetReadSize(m);
    u8 *b = m->base;

    memmove(b, b + m->rd, n);
    CngNet_MSG_ReadTop(m);
    m->wr = n;
}

/* CngNetAQIsHost: in-game network library, net online packet queue is host.
   Tells whether this machine is the session's host.
   Both games. */
// src: MH1 0x0022F0A0
s8 CngNetAQIsHost(CNGAQ *q) {
    return CngIsHost(&q->p2p);
}

/* CngNetAQConnectIdGet: in-game network library, net online packet queue connect ID get.
   Returns this machine's connection id in the session.
   Both games. */
// src: MH1 0x0022F0B0
int CngNetAQConnectIdGet(CNGAQ *q) {
    return CngGetConnectID(&q->p2p) & 0xFF;
}

/* CngNetAQJoinNumGet: in-game network library, net online packet queue join count get.
   Returns the number of players that have joined the session.
   Both games. */
// src: MH1 0x0022F0D0
u8 CngNetAQJoinNumGet(CNGAQ *q) {
    return *CngGetSessionInfo(&q->p2p);
}

/* Returns how empty the command buffer is, from 0 (full) to 5 (empty).
   Both games. */
// src: MH1 0x0022F0F0
u8 CngNetAQBuffCheck(CNGAQ *q) {
    int v = (q->cmdBuf + q->cmdSize - q->cmdNext) * 5;

    return v / q->cmdSize;
}

/* Sets up the buffer of commands to send, with the size of one entry, and clears it.
   Both games. */
// src: MH1 0x0022F130
void CngNetAQBuffInit(CNGAQ *q, u8 *buf, int size, u8 esize) {
    q->cmdBuf = buf;
    q->cmdNext = buf;
    q->cmdSize = size;
    q->esize = esize;
    memset(q->cmdBuf, 0, q->cmdSize);
}

/* Sets up the send buffer and clears it.
   Both games. */
// src: MH1 0x0022F160
void CngNetAQSendBuffInit(CNGAQ *q, u8 *buf, int size) {
    q->sbuf = buf;
    q->scur = buf;
    q->ssize = size;
    memset(q->sbuf, 0, q->ssize);
}

/* CngNetAQHostIPSet: in-game network library, net online packet queue host IP set.
   Sets the host's address to connect to, when one is given.
   Both games. */
// src: MH1 0x0022F180
void CngNetAQHostIPSet(CNGAQ *q, char *ip) {
    if (ip != 0) {
        CngHostIPSet(&q->p2p, ip);
    }
}

/* CngNetAQDropOutSet: in-game network library, net online packet queue drop out set.
   Sets how many polls may pass without a send before CngNetAQPacketReceive reports the link as dropped, and
   restarts that count. Only a send made while the traffic allows it (CngNetAQPacketSend in mode 1) restarts it
   too; receiving does not.
   Both games. */
// src: MH1 0x0022F1B0
void CngNetAQDropOutSet(CNGAQ *q, int n) {
    q->drop = n;
    q->dropPolls = 0;
}

/* CngNetAQNetTimeGet: in-game network library, net online packet queue net time get.
   Returns the session time in milliseconds.
   Both games. */
// src: MH1 0x0022F1C0
f32 CngNetAQNetTimeGet(CNGAQ *q) {
    return 1000.0f * CngSessionTimeGet(&q->p2p);
}

/* CngNetAQDisconnectUserIDGet: in-game network library, net online packet queue disconnect user ID get.
   Returns the id of the player who last disconnected.
   Both games. */
// src: MH1 0x0022F1F0
u8 CngNetAQDisconnectUserIDGet(CNGAQ *q) {
    return q->dropUserId;
}
