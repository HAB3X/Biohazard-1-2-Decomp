/* BOTH GAMES | online > connection > session_messages.c */
/* The mcs session's receiving (the part of online play that keeps the four players' games in step): taking what came in
   from the server's connection (a socket, the system's end of a network link) into a message (CnInet*), and most of the
   CCnNetMsg calls on the session's message buffer (a CngNet_MSG buffer, message_buffer_*.c, with one more word). A
   message here is a block of bytes with a write end (size) and a read place (rd). From Monster Hunter's decomp
   (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt):
   src/main/net/cnmsg01.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "cngnet.h"
#include "capcom/net_tcp.h"
#include "collection_f2.h"
#include "open_source_newlib_decls.h"
#include "session_messages_decls.h"


void CngNet_MSG_Clear(CCnNetMsg *);

void CngNet_MSG_ReadTop(CCnNetMsg *);

/* Code note: declared here with a whole number for the byte (the definition says one byte), so the byte passes through
   unchanged, as in the original. */
void CngNet_MSG_WriteU8(CNGMSG *m, int v);

void CngNet_MSG_WriteFloat32(CCnNetMsg *, f32);

int CngNet_MSG_ReadU16();

int CngNet_MSG_ReadU8();

f32 CngNet_MSG_ReadFloat32(CCnNetMsg *);

void CCnNetMsgBob_Construct(void *, void *);


void tmplCCnNetMsg_CnClear(CCnNetMsg *, void *, int);

int CpInetTcpSelect2();

int CCnNetMsg_CnGetReadSize(CCnNetMsg *);
void CCnNetMsg_CnRead(CCnNetMsg *m, void *dst, int n);
int CnInetCheckMcsPacket2(void *msg, s32 *len);
void CCnNetMsg_CnPurgeData(CCnNetMsg *, int);
int CCnNetMsgBob_CnGetReadSize(CCnNetMsg *);

#ifndef VERSION_F2
/* The session's socket; -1 while there is none.
   Games: File 1 only.
   Versions: Japanese. */
s32 _mcs_sock = -1;
#endif

/* Receives up to 900 bytes from the socket (the numbered line to the other computer) into the message, no more than it
   has room for, and answers the byte count (below 0 for an error). Runs every frame of an online game when the server
   has sent something (CnInetMcsReceive).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230070
int CnInetStreamRecv(int sock, CCnNetMsg *m) {
    int n = m->cap - m->size;
    int r;

    if (n > 900) {
        n = 900;
    }
    r = CpInetTcpRecv(sock, m->buf + m->size, (s16)n);
    if (r > 0) {
        m->size += r;
    }
    return r;
}

/* Remembers the session's socket (the numbered line to the server) and empties its 1,024-byte receive buffer (the
   memory where what arrives waits to be read). Runs when an online game's session starts; answers 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002300D0
int CnInetMcsInitialize(int sock) {
    _mcs_sock = sock;
    tmplCCnNetMsg_CnClear(&mcs_recv_buff, _mcs_recv_buff, 1024);
    return 0;
}

/* Takes every whole packet (block of data) that has come in from the server into out (at most max bytes). The server
   sends two kinds, told apart by their first byte (see CnInetCheckMcsPacket2): a type-1 packet (12 bytes or more, with
   a 12-byte heading) gets a 2-byte front put on it (its length and the mark 0x60), so it reads like the other kind; a
   type-2 packet (2 bytes or more, its first byte its size) goes in as it is. Which messages of the game each kind
   carries is not known yet. Runs every frame of an online game. Answers the byte count, -16 (-0x10) for a broken
   packet, or the socket's error (below 0).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230110
int CnInetMcsReceive(s8 *out, s16 max) {
    int ok;
    int r;
    int t;
    s32 len;

    /* Read from the socket only when it has something waiting. */
    if ((r = CpInetTcpSelect2(_mcs_sock, 2, 0)) > 0) {
        r = CnInetStreamRecv(_mcs_sock, &mcs_recv_buff);
    }
    if (r >= 0 && CCnNetMsg_CnGetReadSize(&mcs_recv_buff) != 0) {
        r = 0;
        ok = 1;
        /* Packet by packet, until one is not whole yet or out is full. */
        while (ok && CCnNetMsg_CnGetReadSize(&mcs_recv_buff)) {
            len = 0;
            t = CnInetCheckMcsPacket2(&mcs_recv_buff, &len);
            if (t < 0) {
                return -0x10;
            }
            switch (t) {
            case 1:
                /* Type 1: a 2-byte front, then the packet. */
                if (len < 12) {
                    return -0x10;
                }
                if (r + len + 2 < max) {
                    out[0] = len + 2;
                    out[1] = 0x60;
                    CCnNetMsg_CnRead(&mcs_recv_buff, out + 2, len);
                    r += len + 2;
                    out += len + 2;
                } else {
                    ok = 0;
                }
                break;
            case 2:
                /* Type 2: the packet as it is. */
                if (len < 2) {
                    return -0x10;
                }
                if (r + len < max) {
                    CCnNetMsg_CnRead(&mcs_recv_buff, out, len);
                    r += len;
                    out += len;
                } else {
                    ok = 0;
                }
                break;
            default:
                ok = 0;
                break;
            }
        }
        /* Drop what was taken; a part packet moves to the front to wait for the rest. */
        CCnNetMsg_CnPurgeData(&mcs_recv_buff, -1);
    }
    return r;
}

/* Looks at the first packet waiting in the receive buffer without taking it, and sets len to its size in bytes. A first
   byte of 40 (0x28) starts a type-1 packet: it skips the second byte and a 2-byte number, and reads the size from the
   fifth and sixth bytes (highest byte first), plus its 12-byte heading; it waits until 6 bytes have come before it
   reads them. Any other first byte is the packet's own size (type 2). Answers 1 or 2 for a whole packet of that type, 0
   when it is not all here yet, -1 for a broken one (a size below 2). CnInetMcsReceive uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230300
int CnInetCheckMcsPacket2(void *msg, s32 *len) {
    CCnNetMsg tmp;
    int t;
    int n;

    /* Read through a copy of the message's notes (where its bytes are and how far they have been read), so the real
       read place does not move. */
    CCnNetMsgBob_Construct(&tmp, msg);
    n = CCnNetMsgBob_CnGetReadSize(&tmp);
    if (n < 2) {
        return 0;
    }
    t = CCnNetMsgBob_CnReadU8(&tmp) & 0xFF;
    CCnNetMsgBob_CnReadU8(&tmp);
    if (t < 2) {
        return -1;
    }
    /* Type 2: the first byte is its size. */
    if (t != 0x28) {
        *len = t;
        if (n < t) {
            return 0;
        }
        return 2;
    }
    if (n < 6) {
        return 0;
    }
    CCnNetMsgBob_CnReadU16(&tmp);
    *len = (CCnNetMsgBob_CnReadU16(&tmp) & 0xFFFF) + 0xC;
    return n >= *len;
}

/* Answers how many unread bytes a message holds. The session uses it while it takes packets in.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002304E0
int CCnNetMsg_CnGetReadSize(CCnNetMsg *m) {
    return m->size - m->rd;
}

/* Answers how many bytes have been written into a message. The session code (mcsls_*, which keeps the online players'
   consoles in step) uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002304F0
int CCnNetMsg_CnGetMsgSize(CCnNetMsg *m) {
    return m->size;
}

/* Answers how many more bytes fit in a message. The session code (mcsls_*) uses it before it adds to a message.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230500
int CCnNetMsg_CnGetBuffSizeLeft(CCnNetMsg *m) {
    return m->cap - m->size;
}

/* Answers the place in memory of a message's next unread byte, so the session code (mcsls_*) can read it there.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230510
u8 *CCnNetMsg_CnGetReadTopPtr(CCnNetMsg *m) {
    return m->buf + m->rd;
}

/* Copies a message's 20 bytes of notes (where its bytes are, its sizes and its read place) into another, so the copy
   can read ahead without moving the first one. "Bob" in Capcom's name: "byte order big", the copy reads numbers highest
   byte first, the internet's order. CnInetCheckMcsPacket2 uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230520
void CCnNetMsgBob_Construct(void *a, void *b) {
    memcpy(a, b, 0x14);
}

/* Answers how many unread bytes a copy of a message's notes (made by CCnNetMsgBob_Construct) still has.
   CnInetCheckMcsPacket2 uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230530
int CCnNetMsgBob_CnGetReadSize(CCnNetMsg *m) {
    return m->size - m->rd;
}

/* Moves a message's read place back to its start and clears its 4-byte value at 0x14 (use not known yet). The session
   code (mcsls_*) uses it to read a message again.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230570
void CCnNetMsg_CnReadTop(CCnNetMsg *m) {
    CngNet_MSG_ReadTop(m);
    m->x14 = 0;
}

/* Empties a message and clears its 4-byte value at 0x14 (use not known yet). The session code (mcsls_*) uses it before
   it builds or receives a new message.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002305A0
void CCnNetMsg_CnClear(CCnNetMsg *m) {
    CngNet_MSG_Clear(m);
    m->x14 = 0;
}

/* Copies the next n bytes of a message into dst and moves the read place on. CnInetMcsReceive uses it each frame of an
   online game to take the packets that came in.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002305E0
void CCnNetMsg_CnRead(CCnNetMsg *m, void *dst, int n) {
    CngNet_MSG_Read((CNGMSG *)m, dst, n);
}

/* Adds a 2-byte number to the end of a message. The session code (mcsls_*) uses it to build what it sends.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002305F0
void CCnNetMsg_CnWriteU16(CCnNetMsg *m, u16 v) {
    CngNet_MSG_WriteU16((CNGMSG *)m, v);
}

/* Adds one byte to the end of a message. The session code (mcsls_*) uses it to build what it sends.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230600
void CCnNetMsg_CnWriteU8(CCnNetMsg *m, int v) {
    CngNet_MSG_WriteU8((CNGMSG *)m, v);
}

/* Adds the network time (the session's shared clock, in seconds, as a 4-byte number with a fraction) to a message. The
   session code that keeps the consoles' clocks together sends it in a ping (a short "are you there?" message that also
   measures how long the answer takes) during an online game.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230610
void CCnNetMsg_CnWriteNetTime(CCnNetMsg *m, f32 t) {
    CngNet_MSG_WriteFloat32(m, t);
}

/* Reads the next 2-byte number from a message. The session code (mcsls_*) uses it on what came in.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230620
int CCnNetMsg_CnReadU16(void *a) {
    return CngNet_MSG_ReadU16(a);
}

/* Reads the next byte from a message. The session code (mcsls_*) uses it on what came in.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230630
int CCnNetMsg_CnReadU8(void *a) {
    return CngNet_MSG_ReadU8(a);
}

/* Reads the network time (the session's shared clock, in seconds, as a 4-byte number with a fraction) from a message.
   The session code (mcsls_*) uses it on the clock messages that came in.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230640
f32 CCnNetMsg_CnReadNetTime(CCnNetMsg *m) {
    return CngNet_MSG_ReadFloat32(m);
}

/* Drops the first n bytes of a message (all it has read when n is 0 or less) and moves the rest to the front; a message
   with nothing left is emptied. CnInetMcsReceive uses it after each read, so a packet that has only partly arrived
   waits at the front for the rest of its bytes.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230650
void CCnNetMsg_CnPurgeData(CCnNetMsg *m, int n) {
    int k;

    if (n <= 0) {
        n = m->rd;
    }
    k = m->size - n;
    if (k <= 0) {
        CCnNetMsg_CnClear(m);
    } else {
        memmove(m->buf, m->buf + n, k);
        m->size = k;
        m->rd = 0;
    }
}

/* CpInetTcpSelect2: CpInet stands for network layer.
   CpInetTcpSelect2 (CpInet: the game's internet calls). Answers 1 when the socket is ready for the question asked: 0
   "is it connected?", 2 "is there something to read?", 3 "is there room to send?" (question 1 is never answered yes).
   Answers 0 when it is not, -6 when question 2 or 3 asks of a socket that is not connected, or AVE's error when the
   socket's status cannot be read. CnInetMcsReceive asks it question 2 each frame before it reads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022DF30
int CpInetTcpSelect2(int sock, int kind) {
    NetTcpStatus st;
    int r;

    r = CpInetTcpGetStatus(sock, &st.state);
    if (r == 0) {
        /* Ask the network system for the socket's state, then test the one wanted. */
        switch (kind) {
        case 0:
            if (st.state == NET_TCP_STATE_CONNECTED) {
                return 1;
            }
            break;
        case 1:
            break;
        case 2:
            if (st.state != NET_TCP_STATE_CONNECTED) {
                return -6;
            } else if (st.recvLen != 0) {
                return 1;
            }
            break;
        case 3:
            if (st.state != NET_TCP_STATE_CONNECTED) {
                return -6;
            } else if (st.sendSpace != 0) {
                return 1;
            }
            break;
        }
    }
    return r;
}
