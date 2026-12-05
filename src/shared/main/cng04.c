/* Online session: the traffic level and sending a message while the session runs.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng04.c. */
#include "mh1/types.h"
#include "cngnet.h"

int mcsls_get_execute_state();

int mcsls_app_push_is_ready();

int mcsls_app_push();

int CngSendMsg(CNGP2P *s, int a1, CNGMSG *msg);

int CngGetTrafficLevel(CNGP2P *s);

// src: MH1 0x0022E5F0
int CngGetTrafficLevel(CNGP2P *s) {
    if (s->state == 3 && mcsls_get_execute_state() != 1 && mcsls_app_push_is_ready(0x2BC) != 0) {
        return 1;
    }
    return 3;
}

// src: MH1 0x0022E650
int CngSendMsg(CNGP2P *s, int a1, CNGMSG *msg) {
    if (s->state != 3) {
        return 0;
    }
    mcsls_app_push(msg->base, msg->wr);
    return 1;
}
