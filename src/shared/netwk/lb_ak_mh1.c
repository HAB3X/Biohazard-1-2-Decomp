/* NETWK.BIN: the lobby's endpoint update and browser draw layers.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_ak.c.
 * MH1's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses. */
#define bsSys D_0023C090
#include "common.h"
#include "mh1/lobby_f.h"
#include "netwk_browser.h"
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

/* Sets the page margins D_0023C090 holds: wide ones for column pages (col nonzero), else by the page's flags; a
   column page of kind 1 with flag 1 also sets D_0023C08C 0x68E81. */
void Page_SetMargins(u8 col, u8 kind) {
    bsSys->x1A = 0x10;
    bsSys->x1C = 0x10;
    bsSys->x1E = 0x14;
    bsSys->x20 = 0x14;
    if (col > 0) {
        bsSys->x1A = 0x30;
        bsSys->x1C = 0x30;
        bsSys->x1E = 0x14;
        bsSys->x20 = 0x14;
        if ((bsSys->x18 & 2) >> 1 && kind == 1) {
            D_0023C08C->unk68E81 = 1;
        }
    } else if (bsSys->x18 & 1) {
        if ((bsSys->x18 & 2) >> 1) {
            if ((bsSys->x18 & 4) >> 2) {
                bsSys->x1A = 0x10;
                bsSys->x1C = 0x10;
            }
            bsSys->x1E = 0x14;
            bsSys->x20 = 0x14;
        }
    } else {
        bsSys->x1C = 0x22;
        bsSys->x1A = 0x22;
        bsSys->x20 = 0x1C;
        bsSys->x1E = 0x1C;
    }
}

/* The same code as _cnet_RecvFromLbs_AnswerSetRoomProperty, other symbols. */
void BsBgImgTrans(void) {
    PageObj_DrawLayer(0);
}

s32 func_00576160(s32, s32);
void func_00571310(NetBsWork *);
void func_00571510(NetBsWork *);

void func_00571270(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(0, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_00571310;
            w->trans = func_00571510;
            w->unk34 = 0.0f;
            w->unk38 = 0.0f;
            w->unk4C = 0;
            w->unk50 = 0;
            w->unk40 = 0.0f;
            w->unk44 = 0.0f;
            w->unk6 = 0;
            w->unk7 = 0;
            w->unkA = 0;
            w->unkC = 0;
            w->unkE = 0;
            w->unk10 = 0;
            w->unk5D = 0;
            D_0023C08C->unk68E7E = 1;
        }
        break;
    }
}

/* The same code as _cnet_RecvFromLbs_NoticeLobbyLeaver, other symbols. */
void BsPageObjTrans(void) {
    PageObj_DrawLayer(1);
}

void func_00571830(NetBsWork *);
void func_00571880(NetBsWork *);

void func_00571790(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(1, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_00571830;
            w->trans = func_00571880;
            w->unk34 = 0.0f;
            w->unk38 = 0.0f;
            w->unk4C = 0;
            w->unk50 = 0;
            w->unk40 = 0.0f;
            w->unk44 = 0.0f;
            w->unk6 = 1;
            w->unk7 = 0;
            w->unkA = 0;
            w->unkC = 0;
            w->unkE = 0;
            w->unk10 = 0;
            D_0023C08C->unk68E7F = 3;
        }
        break;
    }
}

void func_00571830(NetBsWork *w) {
    switch (*((u8 *)D_0023C08C + 0x68E7F)) {
    case 3:
        w->unk6 = 1;
        break;
    case 5:
        w->unk6 = 0x63;
        break;
    }
}
