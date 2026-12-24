/* BOTH GAMES | online > connection > mcs_session_state.c */
/* mcs session: setting its state and recording an error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/mcsls_t01.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "capcom/net_tcp.h"



/* mcsls_set_status: keeping online players in step, set status.
   Moves the online game's session to a new state (connecting, running, error...) and starts that
   state from its first step with its timers at 0. In: st, the state.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002324A0
void mcsls_set_status(int st) {
    mcsls_w.state = st;
    mcsls_w.x09 = 0;
    mcsls_w.x08 = 0;
    mcsls_w.step = 0;
    mcsls_w.x0C = 0;
    mcsls_w.stepTimer = 0;
    mcsls_w.t_que = 0;
}

/* mcsls_set_error: keeping online players in step, set error.
   Records what went wrong with the online game and puts the session in its error state. Only the
   first error is kept: once in the error state, later ones are ignored. In: err, the error; errA and errB, two more
   details.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002324E0
void mcsls_set_error(int err, int errA, int errB) {
    if (mcsls_w.state != MCSLS_ST_ERROR) {
        mcsls_w.err_a = errA;
        mcsls_w.err_b = errB;
        mcsls_w.err = err;
        mcsls_set_status(MCSLS_ST_ERROR);
    }
}

/* mcsls_send_size_get: keeping online players in step, send size get.
   Works out how much of the waiting data can be sent to the other players right now.

   The network can only take so much at a time. In: q, the list of packets waiting (each starts with its own length).
   Out: how many bytes to send: whole packets only, 200 bytes at most, and only while the connection would still have
   7,682 bytes of room left afterwards; 0 when nothing can go. A packet of 40 bytes in the list is treated as a
   fault: error 5 is recorded, with code 0x15, or 0x10 when the connection has also been stalled for too long.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00232530
int mcsls_send_size_get(CCnNetMsg *q) {
    NetTcpStatus st;
    u8 *buf = q->buf;
    int n;
    u16 *win;
    u8 *p;
    int i;

    if (CpInetTcpGetStatus(mcsls_w.sock, &st.state) < 0) {
        return 0;
    }
    n = q->size;
    if (n < 200) {
        if (st.sendSpace - n < 7682) {
            return 0;
        }
        return n;
    }
    for (i = 0, win = &st.sendSpace; p = buf + i, i + *p <= 200; i += *p) {
        if (i == 200) {
            break;
        }
        if (*win - (i + *p) < 7682) {
            return i;
        }
        if (*p == 0x28) {
            mcsls_set_error(5, 0, 0);
            mcsls_w.code = 0x15;
            if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                mcsls_w.code = 0x10;
            }
        }
    }
    return i;
}
