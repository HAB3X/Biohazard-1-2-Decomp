/* Online session: the traffic level and sending a message while the session runs.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng04.c. */
#include "mh1/types.h"
#include "cngnet.h"

int mcsls_get_execute_state();

int mcsls_app_push_is_ready();

int mcsls_app_push();
int mcsls_app_pull(u8 **data, int *tag);
void mcsls_app_purge(void);
void CngNet_MSG_Clear(CNGMSG *m);
void CngNet_MSG_Write();

/* Returns 1 when the session is running and has room to send, and 3 otherwise. */
// src: MH1 0x0022E5F0
int CngGetTrafficLevel(CNGP2P *s) {
    if (s->state == 3 && mcsls_get_execute_state() != 1 && mcsls_app_push_is_ready(0x2BC) != 0) {
        return 1;
    }
    return 3;
}

/* Pushes a message into the session's send queue; returns 0 when the session is not running. */
// src: MH1 0x0022E650
int CngSendMsg(CNGP2P *s, int a1, CNGMSG *msg) {
    if (s->state != 3) {
        return 0;
    }
    mcsls_app_push(msg->base, msg->wr);
    return 1;
}

/* The next message from the session into out, with its sender in *id: a member leaving is taken out of the member
   list (4), game data is appended (1); 0x20 after a session error. */
// src: mh1-xbox CngRecvMsg
#ifdef NON_MATCHING /* 4 differ: the original sets the host flag through one store after a branch */
int CngRecvMsg(CNGP2P *s, u8 *id, CNGMSG *out) {
    u8 *buf;
    int kind;
    int ret = 0;
    int n;
    int i;
    int j;

    if (s->state != 3) {
        if (s->state == 5) {
            return 0x20;
        }
        return 0;
    }
    if ((n = mcsls_app_pull(&buf, &kind)) != 0) {
        if (kind == 0xF) {
            switch (buf[0]) {
            case 1:
                *id = buf[1];
                for (i = 0; i < s->count; i++) {
                    if (s->ids[i] == *id) {
                        break;
                    }
                }
                for (j = i + 1; j < s->count; j++, i++) {
                    s->ids[i] = s->ids[j];
                }
                s->count = s->count - 1;
                if (s->ids[0] == s->id) {
                    s->host = 1;
                } else {
                    s->host = 0;
                }
                ret = 4;
                break;
            }
        } else {
            if (out->wr - out->rd == 0) {
                CngNet_MSG_Clear(out);
            }
            *id = kind;
            CngNet_MSG_Write(out, buf, n);
            ret = 1;
        }
        mcsls_app_purge();
    }
    return ret;
}
#endif
