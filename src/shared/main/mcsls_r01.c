/* mcs session steps: starting and waiting for the other players to attend.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/mcsls_r01.c. */
#include "mh1/types.h"
#include "mh1/mcsls.h"

void mcsls_send_command_syncfrag(int flag);

int mcsls_check_syncflag(int flag);

void mcsls_set_status(int st);

// src: MH1 0x00230C10
void mcsls_r0_init(void) {
    mcsls_set_status(1);
}

// src: MH1 0x00230C20
void mcsls_r0_wait_attend(void) {
    switch (mcsls_w.x07) {
    case 0:
        mcsls_w.x07++;
    case 1:
        if (mcsls_w.x0A % 30 == 0) {
            mcsls_send_command_syncfrag(0);
        }
        mcsls_w.x0A++;
        if (mcsls_check_syncflag(1) != 0) {
            mcsls_set_status(2);
        }
        break;
    }
}
