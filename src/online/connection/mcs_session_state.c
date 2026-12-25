/* BOTH GAMES | online > connection > mcs_session_state.c */
/* mcs session: setting its state and recording an error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/mcsls_t01.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "capcom/net_tcp.h"



/* mcsls_set_status: moves the online game's session to a new state (connecting, running, error...) and starts that
   state from its first step: the step, the step's timer (stepTimer) and the queue timer (t_que) go back to 0, and so do
   three values whose use is not known yet (x08, x09, x0C) (mcsls: keeping online players in step). In: st, the state.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   The session's steps call it each time the session moves to another state.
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

/* mcsls_set_error: records what went wrong with the online game and puts the session in its error state (mcsls: keeping
   online players in step). Only the first error is kept: once in the error state, later ones are ignored. In: err, the
   error; errA and errB, two more details.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   The session's send, receive and poll code calls it when something fails.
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

/* mcsls_send_size_get: works out how much of the waiting data can be sent to the other players right now (mcsls:
   keeping online players in step).

   The network can only take so much at a time. In: q, the list of packets waiting (a packet is one message for
   the other players; each starts with its own length in bytes). Out: how many bytes to send: whole packets only,
   200 bytes at most, and only while the connection would still have 7,682 bytes of room left afterwards (the
   limit the game keeps free; why that number is not known); 0 when nothing can go. A packet of 40 bytes in the
   list is treated as a fault, for reasons not known yet: error 5 is recorded, with code 21 (0x15), or 16 (0x10)
   when the connection has also been stalled for too long.
   Name: worked out from what it does.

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

    /* Ask the connection how much room it has; if it cannot say, send nothing. */
    if (CpInetTcpGetStatus(mcsls_w.sock, &st.state) < 0) {
        return 0;
    }
    /* Under 200 bytes waiting in all: send the lot, if the room allows. */
    n = q->size;
    if (n < 200) {
        if (st.sendSpace - n < 7682) {
            return 0;
        }
        return n;
    }
    /* More: add packets one at a time (i is the bytes so far, p the next packet) while the total stays at 200 or
       under. */
    for (i = 0, win = &st.sendSpace; p = buf + i, i + *p <= 200; i += *p) {
        if (i == 200) {
            break;
        }
        /* This packet would leave too little room: send what came before it. */
        if (*win - (i + *p) < 7682) {
            return i;
        }
        /* A 40-byte packet: record the fault (and keep going). */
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
