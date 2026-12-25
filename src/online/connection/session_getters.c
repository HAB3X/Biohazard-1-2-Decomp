/* BOTH GAMES | online > connection > session_getters.c */
/* The in-game network library's small pieces (Cng: Capcom's code for the link between the players' consoles during an
   online game): reading the session's notes (host or not, this console's number, the players joined, the host's
   address, the session's clock), and the command queue that gathers the game's messages to the other players each frame
   and packs them into one packet (a block of data sent over the network). From Monster Hunter's decomp (mh1-xbox, MIT
   licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt):
   src/main/net/cng05.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "capcom/aqcmd.h"
#include "ps2mem.h"
#include "collection_f2.h"
#include "cri/string_2.h"
#include "session_getters_decls.h"


int CngNet_MSG_Init();

/* CngIsHost: Cng stands for in-game network library.
   CngIsHost (Cng: Capcom's online library). Answers whether this console hosts the online game (the session's "host"
   mark). CngNetAQIsHost asks it. Called during an online game when the code needs to know who hosts it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E860
s8 CngIsHost(CNGP2P *s) {
    return s->isHost;
}

/* CngGetConnectID: Cng stands for in-game network library.
   CngGetConnectID (Cng: Capcom's online library). Answers this console's number in the session (the online game the
   players share). CngNetAQConnectIdGet asks it. Called during an online game when the code needs this console's number.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E870
int CngGetConnectID(CNGP2P *s) {
    return s->me;
}

/* Answers the place in memory of the session's count of joined players, so CngNetAQJoinNumGet can read the count there.
   Called during an online game when the code counts the players.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E880
u8 *CngGetSessionInfo(CNGP2P *s) {
    return (u8 *)&s->num;
}

/* CngHostIPSet: Cng stands for in-game network library.
   CngHostIPSet (Cng: Capcom's online library). Copies the host's address (its IP address: the console's number address
   on the internet, written as text) into the session. CngNetAQHostIPSet uses it before joining.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E890
void CngHostIPSet(CNGP2P *s, char *ip) {
    strcpy(s->ip, ip);
}

/* CngSessionTimeGet: Cng stands for in-game network library.
   CngSessionTimeGet (Cng: Capcom's online library). Answers the session's clock: the seconds since the session started.
   CngNetAQNetTimeGet asks it. Called every frame of an online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E8A0
f32 CngSessionTimeGet(CNGP2P *s) {
    return s->elapsed;
}

/* CngNetAQInit: Cng stands for in-game network library, AQ for online packet queue.
   CngNetAQInit (Cng: Capcom's online library; AQ: the message queue between consoles). Sets the command queue q up:
   clears its 2-byte value at 0x1CC (use not known yet), then its receive and send messages (8,192 bytes each, in
   aq_receive_buff and aq_send_buff; the receive message sits at the very start of the queue's notes, so the queue
   itself is passed for it) and its session link (CngNetMcsP2PInit). Runs as the online game's session is set up
   (func_00821B50).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E8B0
void CngNetAQInit(CNGAQ *q) {
    q->x1CC = 0;
    CngNet_MSG_Init(q, aq_receive_buff, 8192);
    CngNet_MSG_Init(&q->txm, aq_send_buff, 8192);
    CngNetMcsP2PInit(&q->p2p);
}

/* CngNetAQDataPut: Cng stands for in-game network library, AQ for online packet queue.
   CngNetAQDataPut (Cng: Capcom's online library; AQ: the message queue between consoles). Adds one command (a message
   to the other players) to the queue of commands to send: copies pkt into the next slot (each slot is q->esize bytes)
   and marks it with this console's number (kept in the flags byte's lowest five bits, room for 0 to 31). Answers 1, or
   0 when pkt is empty, has no player, length or id, is longer than a slot, or the queue is full. The online game's
   message code (enqueue_outgoing_net_message) uses it whenever it has something to tell the others.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022E900
int CngNetAQDataPut(CNGAQ *q, AQPKT *pkt) {
    AQPKT *slot = (AQPKT *)q->cmdNext;
    u8 *dst = (u8 *)slot + AQPKT_HEAD_SIZE;
    u8 *src = (u8 *)pkt + AQPKT_HEAD_SIZE;
    int cid;
    u8 idv;
    int len;
    u8 flags;
    u16 esz;

    /* Refuse an empty command, or one with no player, length or id. */
    if (pkt == 0) {
        return 0;
    }
    if (pkt->pl == 0 || (len = pkt->len) == 0 || pkt->id == 0) {
        return 0;
    }
    /* Refuse when the queue is full or the command does not fit a slot; else copy its body. */
    esz = q->esize;
    if ((u32)((u8 *)slot + esz) > (u32)(q->cmdBuf + q->cmdSize)) {
        return 0;
    }
    len = len & 0xFF;
    if (len <= esz - AQPKT_HEAD_SIZE) {
        memcpy(dst, src, len);
    } else {
        return 0;
    }
    /* Copy its heading; its length now counts the heading too. */
    slot->pl = pkt->pl;
    slot->kind = pkt->kind;
    slot->len = pkt->len + AQPKT_HEAD_SIZE;
    slot->time = pkt->time;
    slot->id = pkt->id;
    slot->x0A = pkt->x0A;
    /* The flags byte: its three top marks (0xE0) stay; its lowest five bits become this console's number (0 when it
       has none). */
    flags = pkt->flags & 0xE0;
    cid = CngNetAQConnectIdGet(q) & 0xFF;
    if (cid != 0xFF) {
        idv = cid & 0x1F;
    } else {
        idv = 0;
    }
    slot->flags = flags | idv;
    /* On to the next slot; the bytes to send grow by the length rounded up to 4. */
    q->cmdNext = q->cmdNext + q->esize;
    len = slot->len;
    if (len % 4 != 0) {
        len += 4 - len % 4;
    }
    q->bytes = q->bytes + len;
    q->cnt = q->cnt + 1;
    return 1;
}

/* CngNetAQPacketMake: Cng stands for in-game network library, AQ for online packet queue.
   CngNetAQPacketMake (Cng: Capcom's online library; AQ: the message queue between consoles). Builds the packet to send
   from the queued commands, each rounded up to 4 bytes. When they all fit (q->ssize bytes) they all go in order.
   Otherwise the most urgent go first (urgency 4 down to 1, kept in the lowest four bits of a command's third byte, its
   kind: a number 0 to 15); an urgency 4 command that does not fit is kept for the next packet, a less urgent one is
   dropped. Answers 0 when nothing was queued, else 1. CngNetAQPacketSend runs it each time it sends (once a frame
   during an online game).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022EAA0
int CngNetAQPacketMake(CNGAQ *q) {
    int pri;
    int moved = 0;
    u32 used = 0;
    u8 *first = 0;
    int len;
    u8 *p;
    u8 *dst;

    /* Clear the packet; nothing queued: nothing to send. */
    memset(q->sbuf, 0, q->ssize);
    if (q->cnt == 0) {
        return 0;
    }
    p = q->cmdBuf;
    /* Everything fits: copy every command in order and empty the queue. */
    if ((u32)q->bytes <= q->ssize) {
        while (p < q->cmdNext) {
            len = p[3];
            if (len % 4 != 0) {
                len += 4 - len % 4;
            }
            memcpy(q->scur, p, len);
            q->scur = q->scur + len;
            p += q->esize;
        }
        q->bytes = 0;
        q->cnt = 0;
    } else {
        /* Too much: copy by urgency, most urgent first, while there is room. */
        for (pri = 4; pri > 0; pri--) {
            p = q->cmdBuf;
            while (p <= q->cmdNext) {
                if ((p[2] & 0xF) == pri) {
                    len = p[3];
                    if (len % 4 != 0) {
                        len += 4 - len % 4;
                    }
                    if (used + len <= q->ssize) {
                        memcpy(q->scur, p, len);
                        p[2] = 0;
                        used += len;
                        q->scur = q->scur + len;
                        q->bytes = q->bytes - len;
                        q->cnt = q->cnt - 1;
                    } else if (pri >= 4) {
                        if (moved == 0) {
                            first = p;
                            moved++;
                        }
                    } else {
                        p[2] = 0;
                    }
                }
                p += q->esize;
            }
        }
    }
    /* Move the urgent commands left over to the front of the queue, for the next packet; none left: the queue's
       position is cleared (CngNetAQSendBuffReset puts it back at the start). */
    if (first != 0) {
        dst = q->cmdBuf;
        while (first < q->cmdNext) {
            if ((first[2] & 0xF) >= 4) {
                memcpy(dst, first, q->esize);
                first[2] = 0;
                dst += q->esize;
            }
            first += q->esize;
        }
        q->cmdNext = dst;
    } else {
        q->cmdNext = 0;
    }
    return 1;
}

/* CngNetTimeGet: Cng stands for in-game network library.
   CngNetTimeGet (Cng: Capcom's online library). Answers the seconds since its first call, from timer 1, one of the
   console's hardware counters. The first call sets the timer to count horizontal blanks (the TV draws a picture line by
   line; a blank comes after each line). It does that by writing the timer's setting (0x83: count blanks) to the timer's
   control place in the hardware, 0x10000810; the count itself is read from 0x10000800. Each call adds the count since
   the last call, times 1.0256 (a fixed number kept at D_00239C80) and divided by 16,000, so about 15,600 blanks make a
   second. The counter only goes up to 65,535 and then starts again from 0; a call in which that happened adds nothing.
   The session code (CngNetMcsP2PPoll and the session start) uses it for its clock.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002303F0
f32 CngNetTimeGet(void) {
    s32 now;
    s32 d;

    /* The first call: start timer 1 counting. */
    if (m_bTimerInitialized == 0) {
        HW_REG32(0x10000810) = 0;
        HW_REG32(0x10000800) = 0;
        HW_REG32(0x10000810) = 0x83;
        m_bTimerInitialized = 1;
    }
    /* Add the time since the last call. */
    now = HW_REG32(0x10000800);
    d = now - old_time;
    old_time = now;
    if (d > 0) {
        total_time += (f32)(D_00239C80 * ((double)(f32)d / 16.0 / 1000L));
    }
    return total_time;
}
