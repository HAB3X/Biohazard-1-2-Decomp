/* The lobby and mcs messages: receiving the game server's packets from its socket and the CCnNetMsg reader and
   writer.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cnmsg01.c. */
#include "mh1/types.h"
#include "cngnet.h"

extern s32 _mcs_sock;

extern u8 _mcs_recv_buff[];

extern CCnNetMsg mcs_recv_buff;

int CpInetTcpRecv();

void CngNet_MSG_Clear(CCnNetMsg *);

void CngNet_MSG_ReadTop(CCnNetMsg *);

int CngNet_MSG_Read();

int CngNet_MSG_WriteU16();

int CngNet_MSG_WriteU8();

void CngNet_MSG_WriteFloat32(CCnNetMsg *, f32);

int CngNet_MSG_ReadU16();

int CngNet_MSG_ReadU8();

f32 CngNet_MSG_ReadFloat32(CCnNetMsg *);

int CCnNetMsgBob_CnReadU16(void *);

int CCnNetMsgBob_CnReadU8(void *);

void CCnNetMsgBob_Construct(void *, void *);

void *memcpy(void *, void *, u32);

void *memmove(void *, void *, u32);

void tmplCCnNetMsg_CnClear(CCnNetMsg *, void *, int);

int CpInetTcpSelect2();
int CpInetTcpGetStatus(int sock, s16 *st);

typedef struct {
    s16 state;
    s16 unk2;
    u16 unk4;
    u16 unk6;
} CpTcpState; /* 0x8 */
int CCnNetMsg_CnGetReadSize(CCnNetMsg *);
int CCnNetMsg_CnRead();
int CnInetCheckMcsPacket2(void *msg, s32 *len);
void CCnNetMsg_CnPurgeData(CCnNetMsg *, int);
void tmplCCnNetMsg_CnClear(CCnNetMsg *m, void *buf, int size);
int CCnNetMsgBob_CnGetReadSize(CCnNetMsg *);

/* Receives up to 0x384 bytes (and no more than the free space) into the message buffer; returns the byte count. */
// src: MH1 0x00230070
int CnInetStreamRecv(int sock, CCnNetMsg *m) {
    int n = m->cap - m->size;
    int r;

    if (n > 0x384) {
        n = 0x384;
    }
    r = CpInetTcpRecv(sock, m->buf + m->size, (s16)n);
    if (r > 0) {
        m->size += r;
    }
    return r;
}

/* Stores the session socket and empties the 0x400-byte receive buffer. */
// src: MH1 0x002300D0
int CnInetMcsInitialize(int sock) {
    _mcs_sock = sock;
    tmplCCnNetMsg_CnClear(&mcs_recv_buff, _mcs_recv_buff, 0x400);
    return 0;
}

/* Pulls whole packets from the mcs socket into out (at most max bytes): type-1 packets (>= 12 bytes) get a 2 byte
   header (length, 0x60) in front, type-2 packets (>= 2 bytes) are copied as they are. Returns the byte count,
   -0x10 for a corrupt packet or a negative socket error. */
// src: MH1 0x00230110
int CnInetMcsReceive(s8 *out, s16 max) {
    int ok;
    int r;
    int t;
    s32 len;

    if ((r = CpInetTcpSelect2(_mcs_sock, 2, 0)) > 0) {
        r = CnInetStreamRecv(_mcs_sock, &mcs_recv_buff);
    }
    if (r >= 0 && CCnNetMsg_CnGetReadSize(&mcs_recv_buff) != 0) {
        r = 0;
        ok = 1;
        while (ok && CCnNetMsg_CnGetReadSize(&mcs_recv_buff)) {
            len = 0;
            t = CnInetCheckMcsPacket2(&mcs_recv_buff, &len);
            if (t < 0) {
                return -0x10;
            }
            switch (t) {
            case 1:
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
        CCnNetMsg_CnPurgeData(&mcs_recv_buff, -1);
    }
    return r;
}

/* Looks at the first packet in the receive queue: returns 0 = incomplete, -1 = bad, 1 = whole 0x28 packet,
   2 = whole packet; *len gets the packet size. */
// src: MH1 0x00230300
int CnInetCheckMcsPacket2(void *msg, s32 *len) {
    CCnNetMsg tmp;
    int t;
    int n;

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

/* Returns how many unread bytes a message holds. */
// src: MH1 0x002304E0
int CCnNetMsg_CnGetReadSize(CCnNetMsg *m) {
    return m->size - m->rd;
}

/* Returns the number of bytes written to a message. */
// src: MH1 0x002304F0
int CCnNetMsg_CnGetMsgSize(CCnNetMsg *m) {
    return m->size;
}

/* Returns how many more bytes fit in a message. */
// src: MH1 0x00230500
int CCnNetMsg_CnGetBuffSizeLeft(CCnNetMsg *m) {
    return m->cap - m->size;
}

/* Returns a pointer to the next unread byte of a message. */
// src: MH1 0x00230510
u8 *CCnNetMsg_CnGetReadTopPtr(CCnNetMsg *m) {
    return m->buf + m->rd;
}

/* Copies the 0x14-byte header of one message to another. */
// src: MH1 0x00230520
void CCnNetMsgBob_Construct(void *a, void *b) {
    memcpy(a, b, 0x14);
}

/* Returns how many unread bytes a byte-swapped message holds. */
// src: MH1 0x00230530
int CCnNetMsgBob_CnGetReadSize(CCnNetMsg *m) {
    return m->size - m->rd;
}

/* Moves a message's read position back to the start. */
// src: MH1 (mh1-xbox cnmsg01.c)
void CCnNetMsg_CnReadTop(CCnNetMsg *m) {
    CngNet_MSG_ReadTop(m);
    m->x14 = 0;
}

/* Empties a message. */
// src: MH1 0x002305A0
void CCnNetMsg_CnClear(CCnNetMsg *m) {
    CngNet_MSG_Clear(m);
    m->x14 = 0;
}

/* Reads bytes from a message. */
// src: MH1 0x002305E0
int CCnNetMsg_CnRead(int a, int b, int c, int d) {
    return CngNet_MSG_Read(a, b, c, d);
}

/* Appends a 16-bit value to a message. */
// src: MH1 0x002305F0
int CCnNetMsg_CnWriteU16(int a, int b) {
    return CngNet_MSG_WriteU16(a, b);
}

/* Appends one byte to a message. */
// src: MH1 0x00230600
int CCnNetMsg_CnWriteU8(int a, int b) {
    return CngNet_MSG_WriteU8(a, b);
}

/* Appends the network time to a message. */
// src: MH1 0x00230610
void CCnNetMsg_CnWriteNetTime(CCnNetMsg *m, f32 t) {
    CngNet_MSG_WriteFloat32(m, t);
}

/* Reads a 16-bit value from a message. */
// src: MH1 0x00230620
int CCnNetMsg_CnReadU16(void *a) {
    return CngNet_MSG_ReadU16(a);
}

/* Reads one byte from a message. */
// src: MH1 0x00230630
int CCnNetMsg_CnReadU8(void *a) {
    return CngNet_MSG_ReadU8(a);
}

/* Reads the network time from a message. */
// src: MH1 (mh1-xbox cnmsg01.c)
f32 CCnNetMsg_CnReadNetTime(CCnNetMsg *m) {
    return CngNet_MSG_ReadFloat32(m);
}

/* Drops the first n bytes (the read position if n <= 0) and moves the rest to the front. */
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

/* The socket's state (CpInetTcpGetStatus): nonzero when it is ready for kind (0 connected, 2 readable, 3 writable;
   -6 when reading or writing a socket that is not connected). */
// src: mh1-xbox 0x0022DF30
int CpInetTcpSelect2(int sock, int kind) {
    CpTcpState st;
    int r;

    r = CpInetTcpGetStatus(sock, &st.state);
    if (r == 0) {
        switch (kind) {
        case 0:
            if (st.state == 4) {
                return 1;
            }
            break;
        case 1:
            break;
        case 2:
            if (st.state != 4) {
                return -6;
            } else if (st.unk6 != 0) {
                return 1;
            }
            break;
        case 3:
            if (st.state != 4) {
                return -6;
            } else if (st.unk4 != 0) {
                return 1;
            }
            break;
        }
    }
    return r;
}
