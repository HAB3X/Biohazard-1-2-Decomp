/* mcs session: telling the others a player dropped, and the critical error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/mcsls_t03.c. */
#include "mh1/types.h"
#include "mh1/mcsls.h"

void *memcpy(void *dst, const void *src, u32 n);
extern int D_00318330[];
extern int D_00318334[];

int CCnNetMsg_CnWriteU8();

int CCnNetMsg_CnWriteU16();

void mcsls_set_error(int a, int b, int c);

/* Puts a player-drop message into the receive queue as if the system had sent it. */
// src: MH1 0x00232A90
void mcsls_syssend_command_drop2(int a, int b) {
    CCnNetMsg_CnWriteU16(&app_recv_que, 0xF003);
    CCnNetMsg_CnWriteU8(&app_recv_que, 1);
    CCnNetMsg_CnWriteU8(&app_recv_que, a);
    CCnNetMsg_CnWriteU8(&app_recv_que, b);
}

/* Returns the session's error or status code, offset by 0x64 when the second code is set. */
// src: MH1 0x00232B50
int func_001CAAE0(void) {
    if (D_00318334[0] != 0) {
        return D_00318334[0] + 0x64;
    }
    return D_00318330[0];
}

/* Records a critical session error with the given code. */
void mcsls_critical_error(int code) {
    mcsls_set_error(6, code, 0);
    mcsls_w.crit = code;
}

/* Copies 0x14 bytes from src to dst. */
void func_001CAB60(void *dst, void *src) {
    memcpy(dst, src, 0x14);
}

/* Copies 0x14 bytes from src to dst (calls func_001CAB60). */
void func_001CAB50(void *dst, void *src) {
    func_001CAB60(dst, src);
}
