/* mcs session: setting its state and recording an error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/mcsls_t01.c. */
#include "mh1/types.h"
#include "mh1/mcsls.h"

void mcsls_set_status(int st);

void mcsls_set_error(int a, int b, int c);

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

// src: MH1 0x002324E0
void mcsls_set_error(int a, int b, int c) {
    if (mcsls_w.state != 7) {
        mcsls_w.err_a = b;
        mcsls_w.err_b = c;
        mcsls_w.err = a;
        mcsls_set_status(7);
    }
}
