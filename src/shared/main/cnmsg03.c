/* Lobby messages: the 'Bob' (byte-swapped) readers and the mcs execute state.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cnmsg03.c. */
#include "mh1/types.h"
extern u8 D_00318320[16];

extern u8 mcsls_w[];

int CngNet_MSGBOB_ReadU16();

int CCnNetMsg_CnReadU8(void *);

// src: MH1 0x00230710
int CCnNetMsgBob_CnReadU16(void *a) {
    return CngNet_MSGBOB_ReadU16(a);
}

// src: MH1 0x00230720
int CCnNetMsgBob_CnReadU8(void *a) {
    return CCnNetMsg_CnReadU8(a);
}

// src: MH1 0x00230730
int mcsls_get_execute_state(void) {
    return mcsls_w[0x151];
}

void func_001C8840(void) {
    D_00318320[0] = 0;
}
