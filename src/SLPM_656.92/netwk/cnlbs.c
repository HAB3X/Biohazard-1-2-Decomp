/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/cnlbs.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/cnet/cnlbs.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define SetSendData32 SetSendData8
#define __cnet_SetEntryFloorInfo __cnet_ClearEntryFloorInfo
#include "mh1/lbnet_proto.h"
#pragma readonly_strings on
void __cnet_Recv_SearchUser(void);
void func_0055BB50(void);
void func_0055EED0(void);
void func_0055F780(void);
void __cnet_Recv_SearchUser(void);
void func_0055BB50(void);
void func_0055EED0(void);
void func_0055F780(void);

int func_0055A1F0(int unused, int val, int cb);
void func_0055B7C0(void);
void func_0055C290(void);
void func_0055C2D0(void);
void func_0055C310(void);
void func_0055EB80(void);
void func_0055F4E0(void);
void func_0055F6D0(void);

// src: MH1 0x005A4A20
int func_0055A1F0(int unused, int val, int cb) {
    if (CnetSys_w.burst[4].state == 0) {
        CnetSys_w.burst[4].cb = (void *)cb;
        CnetSys_w.burst[4].val = val & 0xFF;
        CnetSys_w.burst[4].state = 1;
        CnetSys_w.burst[4].run = __cnet_bgProg_ReadRoomAllocation;
        CnetSys_w.burst[4].x21 = 0;
        return 0;
    }
    return -1;
}

// src: MH1 0x005A6150
void func_0055B7C0(void) {
    if (CNW(s8, 0xFEC) == 0) {
        func_0055BB50();
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A6D20
void func_0055C290(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(9, 0);
}

// src: MH1 0x005A6D20
void func_0055C2D0(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(10, 0);
}

// src: MH1 0x005A6D20
void func_0055C310(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_ServerMessage();
    }
    _cnetEvent_JumpCallBack(11, 0);
}

// src: MH1 0x005A6150
void func_0055EB80(void) {
    if (CNW(s8, 0xFEC) == 0) {
        func_0055EED0();
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A6150
void func_0055F4E0(void) {
    if (CNW(s8, 0xFEC) == 0) {
        __cnet_Recv_SearchUser();
    }
    _cnet_Return_CallBack(0);
}

// src: MH1 0x005A6150
void func_0055F6D0(void) {
    if (CNW(s8, 0xFEC) == 0) {
        func_0055F780();
    }
    _cnet_Return_CallBack(0);
}
