/* mcs session: telling the others a player dropped, and the critical error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/mcsls_t03.c. */
#include "mh1/types.h"
#include "mh1/mcsls.h"

int CCnNetMsg_CnWriteU8();

int CCnNetMsg_CnWriteU16();

void mcsls_set_error(int a, int b, int c);

void mcsls_syssend_command_drop2(int a, int b);

// src: MH1 0x00232A90
void mcsls_syssend_command_drop2(int a, int b) {
    CCnNetMsg_CnWriteU16(&app_recv_que, 0xF003);
    CCnNetMsg_CnWriteU8(&app_recv_que, 1);
    CCnNetMsg_CnWriteU8(&app_recv_que, a);
    CCnNetMsg_CnWriteU8(&app_recv_que, b);
}

// src: MH1 0x00232B50
void mcsls_critical_error(int code) {
    mcsls_set_error(6, code, 0);
    mcsls_w.crit = code;
}
