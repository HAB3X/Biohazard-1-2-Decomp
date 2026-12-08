/* Online session getters and the packet queue's set-up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng05.c. */
#include "mh1/types.h"
#include "cngnet.h"
#include "ps2mem.h"

extern u8 D_0023BBF8;
extern s32 D_0023BBFC;
extern f32 D_0023BC00;
extern double D_00239C80;    /* 1.0256 */

extern u8 aq_receive_buff[];

extern u8 aq_send_buff[];

char *strcpy(char *, const char *);

/* A queued command. */
typedef struct {
    u16 pl;
    u8 kind;
    u8 len;
    u32 time;
    u16 id;
    u8 x0A;
    u8 x0B;
} AQPKT;    /* 0xC */

void *memcpy(void *, const void *, u32);
void *memset(void *, int, u32);
int CngNetAQConnectIdGet();

int CngNet_MSG_Init();

void CngNetMcsP2PInit(CNGP2P *p);

/* Tells whether this machine hosts the session. */
// src: MH1 0x0022E860
s8 CngIsHost(CNGP2P *s) {
    return s->host;
}

/* Returns this machine's connection id. */
// src: MH1 0x0022E870
int CngGetConnectID(CNGP2P *s) {
    return s->id;
}

/* Returns a pointer to the session's join count. */
// src: MH1 0x0022E880
// src: MH1-SYM 0x0022E880
u8 *CngGetSessionInfo(CNGP2P *s) {
    return (u8 *)&s->count;
}

/* Copies the host's IP address string into the session. */
// src: MH1 0x0022E890
void CngHostIPSet(CNGP2P *s, char *ip) {
    strcpy(s->ip, ip);
}

/* Returns the session's current time. */
// src: MH1 0x0022E8A0
f32 CngSessionTimeGet(CNGP2P *s) {
    return s->t1;
}

/* Sets up the receive and send messages and the peer-to-peer session of a command queue. */
// src: MH1 0x0022E8B0
void CngNetAQInit(CNGAQ *q) {
    q->x1CC = 0;
    CngNet_MSG_Init(q, aq_receive_buff, 0x2000);
    CngNet_MSG_Init(&q->txm, aq_send_buff, 0x2000);
    CngNetMcsP2PInit(&q->p2p);
}

/* Appends a command to the receive packet buffer; 0 when it is empty or does not fit. */
// src: mh1-xbox CngNetAQDataPut
int copy_packet_into_fixed_slot_send_queue(CNGAQ *q, AQPKT *pkt) {
    AQPKT *slot = (AQPKT *)q->rcur;
    u8 *dst = (u8 *)slot + 0xC;
    u8 *src = (u8 *)pkt + 0xC;
    int cid;
    u8 idv;
    int len;
    u8 flags;
    u16 esz;

    if (pkt == 0) {
        return 0;
    }
    if (pkt->pl == 0 || (len = pkt->len) == 0 || pkt->id == 0) {
        return 0;
    }
    esz = q->esize;
    if ((u32)((u8 *)slot + esz) > (u32)(q->rbuf + q->rsize)) {
        return 0;
    }
    len = len & 0xFF;
    if (len <= esz - 0xC) {
        memcpy(dst, src, len);
    } else {
        return 0;
    }
    slot->pl = pkt->pl;
    slot->kind = pkt->kind;
    slot->len = pkt->len + 0xC;
    slot->time = pkt->time;
    slot->id = pkt->id;
    slot->x0A = pkt->x0A;
    flags = pkt->x0B & 0xE0;
    cid = CngNetAQConnectIdGet(q) & 0xFF;
    if (cid != 0xFF) {
        idv = cid & 0x1F;
    } else {
        idv = 0;
    }
    slot->x0B = flags | idv;
    q->rcur = q->rcur + q->esize;
    len = slot->len;
    if (len % 4 != 0) {
        len += 4 - len % 4;
    }
    q->bytes = q->bytes + len;
    q->cnt = q->cnt + 1;
    return 1;
}

/* Builds the packet to send from the buffered commands: all of them when they fit, else the most urgent first;
   urgent ones that do not fit stay for next time. */
// src: mh1-xbox CngNetAQPacketMake
int CngNetAQPacketMake(CNGAQ *q) {
    int pri;
    int moved = 0;
    u32 used = 0;
    u8 *first = 0;
    int len;
    u8 *p;
    u8 *dst;

    memset(q->sbuf, 0, q->ssize);
    if (q->cnt == 0) {
        return 0;
    }
    p = q->rbuf;
    if ((u32)q->bytes <= q->ssize) {
        while (p < q->rcur) {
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
        for (pri = 4; pri > 0; pri--) {
            p = q->rbuf;
            while (p <= q->rcur) {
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
    if (first != 0) {
        dst = q->rbuf;
        while (first < q->rcur) {
            if ((first[2] & 0xF) >= 4) {
                memcpy(dst, first, q->esize);
                first[2] = 0;
                dst += q->esize;
            }
            first += q->esize;
        }
        q->rcur = dst;
    } else {
        q->rcur = 0;
    }
    return 1;
}

/* Seconds since the first call, from the hardware timer 1 (started on the first call, counting H-blanks / 16). */
// src: mh1-xbox CngNetTimeGet
f32 func_001CC130(void) {
    s32 now;
    s32 d;

    if (D_0023BBF8 == 0) {
        HW_REG32(0x10000810) = 0;
        HW_REG32(0x10000800) = 0;
        HW_REG32(0x10000810) = 0x83;
        D_0023BBF8 = 1;
    }
    now = HW_REG32(0x10000800);
    d = now - D_0023BBFC;
    D_0023BBFC = now;
    if (d > 0) {
        D_0023BC00 += (f32)(D_00239C80 * ((double)(f32)d / 16.0 / 1000L));
    }
    return D_0023BC00;
}
