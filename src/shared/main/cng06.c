/* Online packet queue: the send buffer, the session's start and end, and the per-frame poll.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cng06.c. */
#ifdef VERSION_F2   /* File 2's names for these */
#define CngExitSession func_001CF860
#define CngExitSession_online shut_down_online_network
#endif
#include "mh1/types.h"
#include "cngnet.h"

int CngNetAQSessionWait();

void CngSessionStart_online(CNGP2P *p);

int CngSessionStatGet(CNGP2P *s);

void CngNetMcsP2PPoll(CNGP2P *p);

void CngExitSession_online(CNGP2P *p);
void CngExitSession(CNGP2P *p);

/* Rewinds the send buffer, and the receive position when it was unset. */
// src: MH1 0x0022ED30
void CngNetAQSendBuffReset(CNGAQ *q) {
    if (q->rcur == 0) {
        q->rcur = q->rbuf;
    }
    q->scur = q->sbuf;
}

/* Starts the online session of a command queue. */
// src: MH1 (mh1-xbox cng06.c), the three below
void CngNetAQSessionInit_online(CNGAQ *q) {
    CngSessionStart_online(&q->p2p);
}

/* Leaves the session of a command queue. */
void CngNetAQSessionExit(CNGAQ *q) {
    CngExitSession(&q->p2p);
}

/* Leaves the online session of a command queue. */
void CngNetAQSessionExit_online(CNGAQ *q) {
    CngExitSession_online(&q->p2p);
}

/* Returns 1 when the session is running (status 3), and 0 otherwise. */
// src: MH1 (mh1-xbox cng07.c)
int CngNetAQSessionWait(CNGAQ *q) {
    /* match: the same goto as CngNetAQPoll below; a plain if/return folds into xori/sltiu */
    if (CngSessionStatGet(&q->p2p) != 3) {
        goto stopped;
    }
    return 1;
stopped:
    return 0;
}

/* Checks whether the session is running (calls CngNetAQSessionWait). */
int CngNetAQSessionCheck(CNGAQ *q) {
    return CngNetAQSessionWait(q);
}

/* Outbreak's own version (Monster Hunter's has a near match in its unbuilt cng_nm.c). */

/* Runs the session a step and counts it; 1 while the session is running (state 3). */
int CngNetAQPoll(CNGAQ *q) {
    CngNetMcsP2PPoll(&q->p2p);
    q->x1E0++;
    /* match: the goto gives the original's branch over `return 1`; a plain if/return folds into xori/sltiu */
    if (CngSessionStatGet(&q->p2p) != 3) {
        goto stopped;
    }
    return 1;
stopped:
    return 0;
}
