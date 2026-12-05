/* From Monster Hunter G's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/mhg/lobby/cnet/cnlbse_p34.c.
   The functions below compile to the same bytes as Outbreak's. MHG's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MHG's file is
   a declaration here. */
#define VERSION_MHG
#define G_PART 34

#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;


/* Outbreak's value: 0x35 (source: 0x36), 0x49 (source: 0x4B) */
// src: MHG 0x005AD050
int __cnet_SendReq_PieceJoinUser(kind, arg1)
int kind;
int arg1; {
    int cmd;

    switch (kind & 0xFFFF) {
    case 0:
        cmd = SetSendCommand(&send_work, BY_GAME(0x35, 0x39)) & 0xFFFF;
        break;
    case 1:
        cmd = SetSendCommand(&send_work, GV(0x4A, BY_GAME(0x49, 0x4D))) & 0xFFFF;
        break;
    case 2:
        cmd = SetSendCommand(&send_work, GV(0x80, BY_GAME(0x7B, 0x7F))) & 0xFFFF;
        break;
    }
    SetSendData16(&send_work, arg1);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

