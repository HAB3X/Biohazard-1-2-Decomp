/* mcs session: setting its state and recording an error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/mcsls_t01.c. */
#include "mh1/types.h"
#include "mh1/mcsls.h"

/* The send window's stall count that is a critical error (File 2 keeps it in a variable). */
#ifdef VERSION_F2
extern s32 D_0024955C;
#define SWIN_LIMIT D_0024955C
#else
#define SWIN_LIMIT 0x384
#endif

int CpInetTcpGetStatus();

/* Moves the online session to a status and clears its step counters. */
// src: MH1 0x002324A0
void mcsls_set_status(int st) {
    mcsls_w.state = st;
    mcsls_w.x09 = 0;
    mcsls_w.x08 = 0;
    mcsls_w.x07 = 0;
    mcsls_w.x0C = 0;
    mcsls_w.x0A = 0;
    mcsls_w.t_que = 0;
}

/* Records an error code and moves the session to the error status, unless it is already there. */
// src: MH1 0x002324E0
void mcsls_set_error(int a, int b, int c) {
    if (mcsls_w.state != 7) {
        mcsls_w.err_a = b;
        mcsls_w.err_b = c;
        mcsls_w.err = a;
        mcsls_set_status(7);
    }
}

/* How many bytes of whole packets in q fit the socket's free send window (keeping 0x1E02 bytes spare), at most
   0xC8; a 0x28-byte packet in it is reported as error 5. */
// src: mh1-xbox mcsls_send_size_get
int mcsls_send_size_get(CNMSG *q) {
    struct {
        s32 a;
        u16 free;
        s16 pad;
    } st;
    u8 *buf = q->buf;
    int n;
    u16 *win;
    u8 *p;
    int i;

    if (CpInetTcpGetStatus(mcsls_w.sock, &st) < 0) {
        return 0;
    }
    n = q->size;
    if (n < 0xC8) {
        if (st.free - n < 0x1E02) {
            return 0;
        }
        return n;
    }
    for (i = 0, win = &st.free; p = buf + i, i + *p <= 0xC8; i += *p) {
        if (i == 0xC8) {
            break;
        }
        if (*win - (i + *p) < 0x1E02) {
            return i;
        }
        if (*p == 0x28) {
            mcsls_set_error(5, 0, 0);
            mcsls_w.code = 0x15;
            if (mcsls_w.x168 >= SWIN_LIMIT) {
                mcsls_w.code = 0x10;
            }
        }
    }
    return i;
}
