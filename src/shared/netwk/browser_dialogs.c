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

/* The same code as _cnet_RecvFromLbs_NoticeRoomCommer, other symbols. */
void BsVScrlBarTrans(void) {
    PageObj_DrawLayer(2);
}

/* The same code as _cnet_RecvFromLbs_NoticeRoomCommer, other symbols. */
void BsTitleBarTrans(void) {
    PageObj_DrawLayer(2);
}

/* The same code as _cnet_RecvFromLbs_NoticeRoomLeaver, other symbols. */
void BsToolMenuTrans(void) {
    PageObj_DrawLayer(3);
}

void func_00572850(u8 *w) {
    switch (D_0023C08C->unk68E83) {
    case 0:
        w[6] = 0;
        break;
    case 1:
        w[6] = 1;
        break;
    case 2:
        w[6] = 0x63;
        break;
    }
}

/* The same code as _cnet_RecvFromLbs_NoticeAnnexCommer, other symbols. */
void BsSoftKbdTrans(void) {
    PageObj_DrawLayer(4);
}

void func_00572CD0(u8 *w) {
    switch (D_0023C08C->unk68E84) {
    case 2:
        w[6] = 0;
        break;
    case 1:
        w[6] = 1;
        break;
    case 3:
        w[6] = 0x63;
        break;
    }
}

/* Draws layer 8's objects: the pointer. */
// src: MH2 0x0072ED80
// src: MH1 0x005E4C80
void DlgPointer_DrawAll(void) {
    PageObj_DrawLayer(BLAYER_POINTER);
}

void func_00573380(u8 *w) {
    switch (D_0023C08C->unk68E86) {
    case 2:
        w[6] = 0;
        break;
    case 1:
        w[6] = 1;
        break;
    case 3:
        w[6] = 0x63;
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
