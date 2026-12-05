/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/cnlbsg.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbsg.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on
#define CN_MATCH_BUSY CnetSys_w.burst[9].state
#define CN_MATCH_BUSY CNW(u8, 0xF34)

void func_005573E0(void);
void func_00557770(void);
void func_0055F830(void);
void func_005604C0(void);
void func_00560540(void);

// src: MH1 0x005AB680
void func_005573E0(void) {
    SetSendCommand(&send_work, GV(0x1A, 0x18));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

// src: MH1 0x005AB680
void func_00557770(void) {
    SetSendCommand(&send_work, GV(0x25, 0x18));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

// src: MH1 0x005AB680
void func_0055F830(void) {
    SetSendCommand(&send_work, GV(0xf1, 0x18));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

// src: MH1 0x005AB680
void func_005604C0(void) {
    SetSendCommand(&send_work, GV(0xa6, 0x18));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

// src: MH1 0x005AB680
void func_00560540(void) {
    SetSendCommand(&send_work, GV(0xaf, 0x18));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}
