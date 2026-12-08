/* Online library start and stop, and the message buffer's set-up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cngmsg01.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define CnInetNetworkAveTcpEnvSet func_001CCA10

#include "mh1/types.h"
#include "cngnet.h"

extern CNGLIB cng_net_lib_w;

int CnInetNetworkAveTcpEnvSet();

int CnInetNetworkAveTcpPoll();

void CngNet_MSG_Clear(CNGMSG *m);

/* Switches the online network library off and sets its status to 5. */
// src: MH1 0x0022C6A0
void CnInetNetworkCleanup_online(void) {
    if (cng_net_lib_w.on != 0) {
        cng_net_lib_w.on = 0;
        cng_net_lib_w.state = 5;
        CnInetNetworkAveTcpEnvSet(5);
    }
}

/* Polls the network library's status; returns -1 when it is off. */
// src: MH1 0x0022C6E0
int CnInetNetworkStatusCheck(void) {
    if (cng_net_lib_w.on == 0) {
        return -1;
    }
    cng_net_lib_w.state = CnInetNetworkAveTcpPoll();
    return cng_net_lib_w.state;
}

/* Sets up a message over a buffer of the given size and empties it. */
// src: MH1 0x0022C730
void CngNet_MSG_Init(CNGMSG *m, u8 *buf, int cap) {
    m->base = buf;
    m->cap = cap;
    CngNet_MSG_Clear(m);
}

/* Empties a message: both the read and write positions go to zero. */
// src: MH1 0x0022C740
void CngNet_MSG_Clear(CNGMSG *m) {
    m->wr = 0;
    m->rd = 0;
    m->x00 = 0;
}

/* Returns how many unread bytes a message holds. */
// src: MH1 0x0022C750
int CngNet_MSG_GetReadSize(CNGMSG *m) {
    return m->wr - m->rd;
}
