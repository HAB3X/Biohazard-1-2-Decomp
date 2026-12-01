/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/mcsls_t03.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/types.h"

#include "mh1/mcsls.h"
int CpInetTcpGetStatus();
int CCnNetMsg_CnWriteU8();
int CCnNetMsg_CnWriteU16();
int CCnNetMsg_CnWrite();
int CCnNetMsg_CnWriteNetTime(CNMSG *, f32);
int mcsls_calc_master_id();
void mcsls_set_status(int st);
void mcsls_set_error(int a, int b, int c);
void mcsls_syssend_command_drop2(int a, int b);


// src: MH1 0x00232A90
void mcsls_syssend_command_drop2(int a, int b) {
    CCnNetMsg_CnWriteU16(&app_recv_que, 0xF003);
    CCnNetMsg_CnWriteU8(&app_recv_que, 1);
    CCnNetMsg_CnWriteU8(&app_recv_que, a);
    CCnNetMsg_CnWriteU8(&app_recv_que, b);
}

int mcsls_get_error_code(void);


// src: MH1 0x00232B50
void mcsls_critical_error(int code) {
    mcsls_set_error(6, code, 0);
    mcsls_w.crit = code;
}

void mcsls_force_drop(u32 n);

u16 mcsls_get_ping_ave(int n);
