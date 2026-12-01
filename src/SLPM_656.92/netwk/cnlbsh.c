/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/SLPM_654.28/netwk/cnlbsh.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsh.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on
void __cnet_Recv_ServerMessage(void);
void __cnet_Recv_MailMessage(void);

void func_00558280(void);
void func_005582B0(void);
void func_0055F200(void);

// src: MH1 0x005ADAC0
void func_00558280(void) {
    __cnet_Recv_ServerMessage();
    CNEVT(7, 7);
}

// src: MH1 0x005ADAC0
void func_005582B0(void) {
    __cnet_Recv_ServerMessage();
    CNEVT(8, 8);
}

// src: MH1 0x005ADAC0
void func_0055F200(void) {
    __cnet_Recv_MailMessage();
    CNEVT(3, 3);
}
