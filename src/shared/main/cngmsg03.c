/* Message buffers: reading a big-endian halfword.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cngmsg03.c. */
#include "mh1/types.h"
#include "cngnet.h"

void CngNet_MSG_Read(CNGMSG *m, u8 *dst, int n);

u16 CngNetSwapByteU16(u16 v);

/* Reads a 16-bit value from a message and swaps its bytes. */
// src: MH1 0x0022C9B0
u16 CngNet_MSGBOB_ReadU16(CNGMSG *m) {
    u16 v;

    CngNet_MSG_Read(m, (u8 *)&v, 2);
    v = CngNetSwapByteU16(v);
    return v;
}
