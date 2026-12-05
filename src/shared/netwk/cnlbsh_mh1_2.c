/* NETWK.BIN: lobby server packet readers for bytes, words and strings.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsh.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#include "common.h"
#include "mh1/lbnet_proto.h"

int GetRecvData8();

int GetRecvData16();

int GetRecvData32();

// src: MH1 0x005ADD20
void __cnet_Recv_Byte(a0)
void *a0; {
    GetRecvData8(a0, recv_work);
}

// src: MH1 0x005ADE10
void __cnet_Recv_WordWord(a0, a1)
void *a0;
void *a1; {
    GetRecvData16(a1, GetRecvData16(a0, recv_work));
}

// src: MH1 0x005ADE50
void __cnet_Recv_WordLong(a0, a1)
void *a0;
void *a1; {
    GetRecvData32(a1, GetRecvData16(a0, recv_work));
}

// src: MH1 0x005ADE50 (the same code as __cnet_Recv_WordLong, other symbols)
void func_00558A00(a0, a1)
void *a0;
void *a1; {
    GetRecvData8(a1, GetRecvData16(a0, recv_work));
}
