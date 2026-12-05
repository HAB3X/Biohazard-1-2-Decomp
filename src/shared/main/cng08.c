/* Online packet queue: sending and receiving packets through the session, and its buffers and settings.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng08.c. */
#include "mh1/types.h"
#include "cngnet.h"

int CngNet_MSG_Clear();

int CngNet_MSG_Write();

void *memset(void *, int, int);

int CngNetAQdataToObj();

s8 CngIsHost(CNGP2P *s);

int CngGetConnectID(CNGP2P *s);

u8 *CngGetSessionInfo(CNGP2P *s);

void CngHostIPSet(CNGP2P *s, char *ip);

f32 CngSessionTimeGet(CNGP2P *s);

int CngNetAQdataToObj();

int CngNetAQPacketMake();

void CngNetAQImageTrans(CNGAQ *q);

int CngRecvMsg();

int CngNet_MSG_GetReadSize();

int CngNet_MSG_ReadTop();

void *memmove(void *, const void *, int);

int CngNetAQConnectIdGet();

int CngSendMsg(CNGP2P *s, int a1, CNGMSG *msg);

int CngGetTrafficLevel(CNGP2P *s);

void CngNetAQSendBuffReset(CNGAQ *q);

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
        q->x1E0 = 0;
        if (CngNetAQPacketMake(q) != 0) {
            CngNetAQImageTrans(q);
            CngSendMsg(&q->p2p, 0, &q->txm);
            CngNetAQSendBuffReset(q);
            ret = 1;
        }
    }
    return ret;
}

// src: MH1 0x0022EEF0
void CngNetAQImageTrans(CNGAQ *q) {
    u8 *img = q->sbuf;

    CngNet_MSG_Clear(&q->txm);
    CngNet_MSG_Write(&q->txm, img, (int)q->scur - (int)q->sbuf);
}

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
        q->x1CE = id;
        break;
    }
    if (ret == 0 && CngNet_MSG_GetReadSize(q) != 0) {
        ret = 0x80;
    }
    if (q->x1E0 > q->drop) {
        q->x1E0 = 0;
        ret = 0x40;
    }
    return ret;
}

// src: MH1 0x0022F010
u8 *CngNetAQDataSearch(CNGAQ *q) {
    if (q->rxm.rd < q->rxm.wr) {
        return q->rxm.base + q->rxm.rd;
    }
    return 0;
}

// src: MH1 0x0022F040
int CngNetAQDataTrans2Work(CNGAQ *q, u8 *w) {
    return CngNetAQdataToObj(w, q);
}

// src: MH1 0x0022F050
void CngReceiveBuffAdjust(CNGMSG *m) {
    int n = CngNet_MSG_GetReadSize(m);
    u8 *b = m->base;

    memmove(b, b + m->rd, n);
    CngNet_MSG_ReadTop(m);
    m->wr = n;
}

// src: MH1 (mh1-xbox cng08.c)
s8 CngNetAQIsHost(CNGAQ *q) {
    return CngIsHost(&q->p2p);
}

// src: MH1 0x0022F0B0
int CngNetAQConnectIdGet(CNGAQ *q) {
    return CngGetConnectID(&q->p2p) & 0xFF;
}

// src: MH1 0x0022F0D0
u8 CngNetAQJoinNumGet(CNGAQ *q) {
    return *CngGetSessionInfo(&q->p2p);
}

// src: MH1 0x0022F0F0
u8 CngNetAQBuffCheck(CNGAQ *q) {
    int v = (q->rbuf + q->rsize - q->rcur) * 5;

    return v / q->rsize;
}

// src: MH1 0x0022F130
void CngNetAQBuffInit(CNGAQ *q, u8 *buf, int size, u8 esize) {
    q->rbuf = buf;
    q->rcur = buf;
    q->rsize = size;
    q->esize = esize;
    memset(q->rbuf, 0, q->rsize);
}

// src: MH1 0x0022F160
void CngNetAQSendBuffInit(CNGAQ *q, u8 *buf, int size) {
    q->sbuf = buf;
    q->scur = buf;
    q->ssize = size;
    memset(q->sbuf, 0, q->ssize);
}

// src: MH1 0x0022F180
void CngNetAQHostIPSet(CNGAQ *q, char *ip) {
    if (ip != 0) {
        CngHostIPSet(&q->p2p, ip);
    }
}

// src: MH1 0x0022F1B0
void CngNetAQDropOutSet(CNGAQ *q, int n) {
    q->drop = n;
    q->x1E0 = 0;
}

// src: MH1 0x0022F1C0
f32 CngNetAQNetTimeGet(CNGAQ *q) {
    return 1000.0f * CngSessionTimeGet(&q->p2p);
}

// src: MH1 0x0022F1F0
u8 CngNetAQDisconnectUserIDGet(CNGAQ *q) {
    return q->x1CE;
}
