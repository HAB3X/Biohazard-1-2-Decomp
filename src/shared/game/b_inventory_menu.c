/* GAME.BIN: the inventory menu: cursor moves, the two confirm handlers, the state machine that picks up an item, and the snapshot restore */

#include "uiscreen.h"
#include "ver.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_0048BF7E[];
extern u8 D_0048C016[];
extern u8 D_00720BE0[];

void func_006AE930(void);
void rebuild_visible_player_ui_list_with_local_player_first_candidate(void);
void func_006AD960(UiScreen *s, u8 player, s32 a);
void func_006B1D00(void);
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit);

/* Tells whether the selected player's screen must close, and closes it when it must. */
s32 func_006AEF40(void) {
    DrawObjFull *p;
    s32 me = D_0048BF7D[0];
    u8 sel = D_0023BFBC->sel;

    if (sel != me) {
        return 0;
    }
    p = &D_00476DD0[sel];
    if (p->unkBA0 & VER(0x120, 0x140)) {
        func_006AE930();
        return 1;
    }
    if (p->unk54F != 9 && D_0048BF7E[0] == 0) {
        func_006AE930();
        return 1;
    }
    if ((D_0048C016[0] & (1 << me)) == 1) {
        func_006AE930();
        return 1;
    }
    return 0;
}

/* Draws the player status screen: rebuilds its list and draws the page the screen is on. */
void func_006AF010(void) {
    u8 *page = D_00720BE0;
    s32 i;

    if (func_006AEF40() != 1) {
        rebuild_visible_player_ui_list_with_local_player_first_candidate();
        for (i = 0; i < 4; i++) {
            if (D_0023BFBC->players[i] != 0xFF) {
                func_006AD960(D_0023BFBC, D_0023BFBC->players[i], 0);
            }
        }
        switch (page[0]) {
        case 0:
            func_006B1D00();
            break;
        case 1:
            break;
        }
        D_0023BFBC->unk6 += 0x100;
    }
}

/* Moves a menu cursor by the pressed direction (steps of 2 vertically, 1 horizontally) within a limit; returns 1
   if it moved. */
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit) {
    u16 bits = s->repeat;
    s32 v;

    if ((bits & 1) && (v = *cur - 2) >= 0) {
        *cur = v;
    } else if ((bits & 2) && (v = *cur + 2) < limit) {
        *cur = v;
    } else if ((bits & 8) && (v = *cur) < limit - 1) {
        *cur = v + 1;
    } else if ((bits & 4) && (v = *cur) > 0) {
        *cur = v - 1;
    } else {
        return 0;
    }
    return 1;
}
