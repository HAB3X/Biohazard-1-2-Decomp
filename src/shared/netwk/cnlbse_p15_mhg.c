/* From Monster Hunter G's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/mhg/lobby/cnet/cnlbse_p15.c.
   The functions below compile to the same bytes as Outbreak's. MHG's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MHG's file is
   a declaration here. */
#define VERSION_MHG
#define G_PART 15

#define __cnet_SendReq_PieceCount __cnet_SendReq_PieceExit
#include "mh1/lbnet_proto.h"
#include "netwk_ver.h"
#pragma readonly_strings on

typedef struct { s16 a, b, c; } CPLACE3;

typedef struct { s8 val; u8 pad[6]; } R7;


/* Outbreak's value: 0x31 (source: 0x32), 0x45 (source: 0x46) */
// src: MHG 0x005ACED0 (the code of MHG's __cnet_SendReq_PieceCount; sends 0x6203 AREACOUNT (query); sends 0x6301 ROOMSCOUNT (query); sends 0x6401 SLOTCOUNT (query))
int __cnet_SendReq_PieceExit(kind)
int kind; {
    int cmd;

    switch (kind & 0xFFFF) {
    case 0:
        cmd = SetSendCommand(&send_work, BY_GAME(0x31, 0x35)) & 0xFFFF;
        break;
    case 1:
        cmd = SetSendCommand(&send_work, BY_GAME(0x45, 0x49)) & 0xFFFF;
        break;
    case 2:
        cmd = SetSendCommand(&send_work, GV(0x7B, BY_GAME(0x76, 0x7A))) & 0xFFFF;
        break;
    }
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

