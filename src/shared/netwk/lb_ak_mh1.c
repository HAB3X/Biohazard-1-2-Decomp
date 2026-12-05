/* NETWK.BIN: the lobby's endpoint update and browser draw layers.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_ak.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define bsSys D_0023C090
#include "common.h"
#include "mh1/lobby_f.h"
extern BSSYS *bsSys;

// src: MH1 0x005E2C00
void UpdateEndpoint(int x, int y) {
    if (bsSys->x10 < y) {
        bsSys->x10 = y;
        bsSys->x22 = 0x20490 / bsSys->x10;
        if (bsSys->x10 > 0x17C) {
            bsSys->x2A = 1;
        }
    }
    if (x >= bsSys->x0C) {
        bsSys->x0C = x;
        bsSys->x26 = 0x4EB40 / bsSys->x0C;
        if (bsSys->x0C > 0x248) {
            bsSys->x2B = 1;
        }
    }
}

s32 Page_IsDataPage(void) {
    switch (D_0023C090->x30) {
    case 1:
    case 2:
    case 4:
    case 5:
        return 1;
    }
    return 0;
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void BsBgImgTrans(void) {
    PageObj_DrawLayer(0);
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void BsPageObjTrans(void) {
    PageObj_DrawLayer(1);
}
