/* Online session getters and the packet queue's set-up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng05.c. */
#include "mh1/types.h"
#include "cngnet.h"

extern u8 aq_receive_buff[];

extern u8 aq_send_buff[];

char *strcpy(char *, const char *);

int CngNet_MSG_Init();

void CngNetMcsP2PInit(CNGP2P *p);

s8 CngIsHost(CNGP2P *s);

int CngGetConnectID(CNGP2P *s);

u8 *CngGetSessionInfo(CNGP2P *s);

void CngHostIPSet(CNGP2P *s, char *ip);

f32 CngSessionTimeGet(CNGP2P *s);

// src: MH1 0x0022E860
s8 CngIsHost(CNGP2P *s) {
    return s->host;
}

// src: MH1 0x0022E870
int CngGetConnectID(CNGP2P *s) {
    return s->id;
}

// src: MH1 0x0022E880
// src: MH1-SYM 0x0022E880
u8 *CngGetSessionInfo(CNGP2P *s) {
    return (u8 *)&s->count;
}

// src: MH1 0x0022E890
void CngHostIPSet(CNGP2P *s, char *ip) {
    strcpy(s->ip, ip);
}

// src: MH1 0x0022E8A0
f32 CngSessionTimeGet(CNGP2P *s) {
    return s->t1;
}

// src: MH1 0x0022E8B0
void CngNetAQInit(CNGAQ *q) {
    q->x1CC = 0;
    CngNet_MSG_Init(q, aq_receive_buff, 0x2000);
    CngNet_MSG_Init(&q->txm, aq_send_buff, 0x2000);
    CngNetMcsP2PInit(&q->p2p);
}
