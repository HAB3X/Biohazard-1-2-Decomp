/* NETWK.BIN: the browser's dialogs: the background, scroll bars, title bar, menus and pointer.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_dialogs.c.
 * MH2's names stay in the code; the game's
 * symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
 * Everything else of MH2's file is
 * a declaration here. */
#define DlgBox_DrawAll BsDialogTrans
#define DlgPointer_DrawAll BsCursorTrans

#include "mh2/common.h"
#include "mh2/net_save.h"
#include "mh2/browser.h"
#include "mh2/html.h"
#include "mh2/render_state.h"
#include "mh2/lobby_globals.h"
#include "mh2/pad.h"
#include "mh2/bgm.h"
#include "mh2/chat_box.h"
#include "mh2/kbd.h"
#include "mh2/text.h"
#include "mh2/font.h"
#include "mh2/net_file_save.h"
#include "mh2/net_mode.h"
#include "netwk_browser.h"

#pragma optimization_level 4

/* The same code as _cnet_RecvFromLbs_NoticeRoomCommer, other symbols. */
void BsHScrlBarTrans(void) {
    PageObj_DrawLayer(2);
}

void func_00571B40(NetBsWork *);
void func_00571C20(NetBsWork *);
s32 func_00576160(s32, s32);
extern u8 *D_0023C090;

void func_00571A60(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(2, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_00571B40;
            w->trans = func_00571C20;
            w->unk34 = 0x270 - *(s16 *)(D_0023C090 + 0x20);
            w->unk38 = *(s16 *)(D_0023C090 + 0x1A);
            w->unk4C = 0;
            w->unk50 = 0;
            w->unk40 = 16.0f;
            w->unk44 = 380.0f;
            w->unk6 = 0;
            w->unk7 = 0;
            w->unkA = 0;
            w->unkC = 0;
            w->unkE = 0;
            w->unk10 = 0;
            w->unk30 = 0;
            *((u8 *)D_0023C08C + 0x68E80) = 2;
        }
        break;
    }
}

void func_00571B40(NetBsWork *w) {
    switch (*((u8 *)D_0023C08C + 0x68E80)) {
    case 1:
        w->unk6 = 0;
        break;
    case 2:
        w->unk6 = 1;
        break;
    case 3:
        w->unk6 = 2;
        if (w->unk30++ > 2) {
            w->unk30 = 0;
            *((u8 *)D_0023C08C + 0x68E80) = 2;
        }
        break;
    case 4:
        w->unk6 = 3;
        if (w->unk30++ > 2) {
            w->unk30 = 0;
            *((u8 *)D_0023C08C + 0x68E80) = 2;
        }
        break;
    case 5:
        w->unk6 = 0x63;
        break;
    }
}

/* The same code as _cnet_RecvFromLbs_NoticeRoomCommer, other symbols. */
void BsVScrlBarTrans(void) {
    PageObj_DrawLayer(2);
}

void func_005720B0(NetBsWork *);
void func_00572190(NetBsWork *);

void func_00571FD0(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(2, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_005720B0;
            w->trans = func_00572190;
            w->unk34 = *(s16 *)(D_0023C090 + 0x1E);
            w->unk38 = 0x19C - *(s16 *)(D_0023C090 + 0x1C);
            w->unk4C = 0;
            w->unk50 = 0;
            w->unk40 = 584.0f;
            w->unk44 = 16.0f;
            w->unk6 = 0;
            w->unk7 = 0;
            w->unkA = 0;
            w->unkC = 0;
            w->unkE = 0;
            w->unk10 = 0;
            w->unk30 = 0;
            *((u8 *)D_0023C08C + 0x68E81) = 2;
        }
        break;
    }
}

void func_005720B0(NetBsWork *w) {
    switch (*((u8 *)D_0023C08C + 0x68E81)) {
    case 1:
        w->unk6 = 0;
        break;
    case 2:
        w->unk6 = 1;
        break;
    case 3:
        w->unk6 = 2;
        if (w->unk30++ > 2) {
            w->unk30 = 0;
            *((u8 *)D_0023C08C + 0x68E81) = 2;
        }
        break;
    case 4:
        w->unk6 = 3;
        if (w->unk30++ > 2) {
            w->unk30 = 0;
            *((u8 *)D_0023C08C + 0x68E81) = 2;
        }
        break;
    case 5:
        w->unk6 = 0x63;
        break;
    }
}

/* The same code as _cnet_RecvFromLbs_NoticeRoomCommer, other symbols. */
void BsTitleBarTrans(void) {
    PageObj_DrawLayer(2);
}

void func_005724E0(NetBsWork *);
void func_00572560(NetBsWork *);

void func_005723F0(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(2, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_005724E0;
            w->trans = func_00572560;
            w->unk34 = *(s16 *)(D_0023C090 + 0x1E);
            w->unk38 = 0x1AC - *(s16 *)(D_0023C090 + 0x1C);
            w->unk4C = 0;
            w->unk50 = 0;
            w->unk40 = 0x280 - *(s16 *)(D_0023C090 + 0x1E) - *(s16 *)(D_0023C090 + 0x20);
            w->unk44 = 20.0f;
            w->unk6 = 0;
            w->unk7 = 0;
            w->unkA = 0;
            w->unkC = 0;
            w->unkE = 0;
            w->unk10 = 0;
            *((u8 *)D_0023C08C + 0x68E82) = 1;
        }
        break;
    }
}

void func_005724E0(NetBsWork *w) {
    switch (D_0023C08C->unk68E82) {
    case 4:
        w->unk6 = 0;
        break;
    case 1:
        w->unk6 = 1;
        break;
    case 2:
        w->unk6 = 2;
        break;
    case 3:
        w->unk6 = 3;
        break;
    case 5:
        w->unk6 = 0x63;
        break;
    }
}

/* The same code as _cnet_RecvFromLbs_NoticeRoomLeaver, other symbols. */
void BsToolMenuTrans(void) {
    PageObj_DrawLayer(3);
}

void func_00572850(NetBsWork *);
void func_005728B0(NetBsWork *);

void func_005727B0(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(3, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_00572850;
            w->trans = func_005728B0;
            w->unk34 = 200.0f;
            w->unk38 = 150.0f;
            w->unk4C = 0;
            w->unk50 = 0;
            w->unk40 = 200.0f;
            w->unk44 = 150.0f;
            w->unk6 = 0;
            w->unk7 = 0;
            w->unkA = 0;
            w->unkC = 0;
            w->unkE = 0;
            w->unk10 = 0;
            D_0023C08C->unk68E83 = 0;
        }
        break;
    }
}

void func_00572850(NetBsWork *w) {
    switch (D_0023C08C->unk68E83) {
    case 0:
        w->unk6 = 0;
        break;
    case 1:
        w->unk6 = 1;
        break;
    case 2:
        w->unk6 = 0x63;
        break;
    }
}

u32 strlen(const char *);
char *strcpy(char *, const char *);
extern char D_005F3548[];
void func_00553470(s32, u8, u16, char *);

void func_00572A80(char *msg, s16 len, s32 color) {
    if ((u32)len > 0xFF) {
        len = 0xFF;
    }
    if (strlen(msg) > 0xFF) {
        strcpy((char *)D_0023C08C + 0x68E89, D_005F3548);
    } else {
        strcpy((char *)D_0023C08C + 0x68E89, msg);
    }
    func_00553470(0, color, len, msg);
}

extern s16 D_003064D8[];
extern u32 D_003064D0[];
void set_active_font_horizontal_and_vertical_glyph_sizes_candidate(s32, s32);
s32 func_00553820(u8 *, s32, s32);
void func_00554E60(s32);
void SoftKeyboard_exit(void);
void SoftKeyboard_pos_set(f32 x, s16 y);

/* The soft keyboard's page while a name is typed on screen: puts the keyboard up (0), or on its answer ends it and
   returns the name field of the browser's work (1 accepted, -1 cancelled: the field's first byte is then -1), else 0. */
void *func_00572B30(void) {
    s8 r;

    set_active_font_horizontal_and_vertical_glyph_sizes_candidate(0x16, 0x16);
    r = func_00553820(&D_0023C08C->unk68E88[1], D_003064D8[0], (s16)(D_003064D0[0] % 0xFFFF));
    switch (r) {
    case 1:
        SoftKeyboard_exit();
        return &D_0023C08C->unk68E88[1];
    case -1:
        SoftKeyboard_exit();
        *(s8 *)&D_0023C08C->unk68E88[1] = -1;
        return &D_0023C08C->unk68E88[1];
    case 0:
        SoftKeyboard_pos_set(64.0f, 0x12C);
        func_00554E60(0);
        break;
    }
    return 0;
}

/* The same code as _cnet_RecvFromLbs_NoticeAnnexCommer, other symbols. */
void BsSoftKbdTrans(void) {
    PageObj_DrawLayer(4);
}

void func_00572CD0(NetBsWork *);
void func_00572D30(NetBsWork *);

void func_00572C30(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(4, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_00572CD0;
            w->trans = func_00572D30;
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
            D_0023C08C->unk68E84 = 2;
        }
        break;
    }
}

void func_00572CD0(NetBsWork *w) {
    switch (D_0023C08C->unk68E84) {
    case 2:
        w->unk6 = 0;
        break;
    case 1:
        w->unk6 = 1;
        break;
    case 3:
        w->unk6 = 0x63;
        break;
    }
}

/* Draws layer 8's objects: the pointer. */
// src: MH2 0x0072ED80
// src: MH1 0x005E4C80
void DlgPointer_DrawAll(void) {
    PageObj_DrawLayer(BLAYER_POINTER);
}

void func_00573380(NetBsWork *);
void func_005733E0(NetBsWork *);

void func_005732C0(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(8, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_00573380;
            w->trans = func_005733E0;
            w->unk34 = 150.0f;
            w->unk38 = 100.0f;
            w->unk4C = 0;
            w->unk50 = 0;
            w->unk40 = 20.0f;
            w->unk44 = 20.0f;
            w->unk6 = 0;
            w->unk7 = 0;
            w->unkA = 0;
            w->unkC = 5;
            w->unkE = 0;
            w->unk10 = 0;
            D_0023C08C->unk68E86 = 1;
            *((u8 *)D_0023C08C + 0x68E88) = 0;
        }
        break;
    }
}

void func_00573380(NetBsWork *w) {
    switch (D_0023C08C->unk68E86) {
    case 2:
        w->unk6 = 0;
        break;
    case 1:
        w->unk6 = 1;
        break;
    case 3:
        w->unk6 = 0x63;
        break;
    }
}

/* Draws layer 6's objects: the dialog box. */
// src: MH2 0x0072F660
// src: MH1 0x005E54A0
void DlgBox_DrawAll(void) {
    PageObj_DrawLayer(BLAYER_BOX);
}

#pragma explicit_zero_data on
#pragma explicit_zero_data reset

void func_00573C60(NetBsWork *);
void func_00573E50(NetBsWork *);

void func_00573BC0(s32 mode) {
    NetBsWork *w;

    switch (mode) {
    case 1:
        w = (NetBsWork *)func_00576160(6, 0);
        if (w != 0) {
            w->drawn = 1;
            w->active = 1;
            w->task = func_00573C60;
            w->trans = func_00573E50;
            w->unk34 = 213.0f;
            w->unk38 = 128.0f;
            w->unk4C = 0;
            w->unk50 = 0;
            w->unk40 = 213.0f;
            w->unk44 = 128.0f;
            w->unk6 = 0;
            w->unk7 = 1;
            w->unkA = 0;
            w->unkC = 0;
            w->unkE = 0;
            w->unk10 = 0;
            D_0023C08C->unk68E85 = 1;
        }
        break;
    }
}
