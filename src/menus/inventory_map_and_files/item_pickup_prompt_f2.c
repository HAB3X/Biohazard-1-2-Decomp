// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | menus > inventory map and files > item_pickup_prompt_f2.c */
/* GAME.BIN, File 2: the item pickup prompt. */
#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "model.h"
#include "uiscreen.h"
#include "game.h"
#include "engine_sound_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "player_movement.h"

extern u16 D_00723EA0[];
void func_005C3950(DrawObjFull *o, s32 a);

/* The item pickup prompt. Mode 0 returns 1 when the player cancels it (cancel pressed, and confirm not), and 0
   otherwise. Mode 1 gives the player the chosen item through the pickup route, clears the pending pickup and ends
   the prompt.
   File 2 only. */
s32 update_item_prompt(DrawObjFull *o, s32 mode) {
    s32 item;
    u8 picked;
    s32 flags;

    switch (mode) {
    case 0:
        func_005C3950(o, 0);
        if (gGame.unkB4[0] < 2) {
            flags = o->ctrl.pressed;
            if (!(flags & CTRL_CONFIRM)) {
                if (flags & CTRL_RUN) {
                    clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                    return 1;
                }
                return 0;
            }
        }
        if (D_00723EA0[0] & 0x10) {
            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            return 1;
        }
        break;
    case 1:
        if (gGame.unkB4[1] == 1) {
            play_bank_sound_default(5, 0);
        } else {
            play_bank_sound_default(8, 0);
        }
        picked = o->items[gItemCursor[0]];
        item = picked;
        Item_TakeConfirmed(o, picked);
        if (item != 0 && item == o->items[gItemCursor[0]]) {
            clear_answer_and_send_item_message(o, 2, item);
        }
        clear_answer_and_send_item_message(o, 2, o->pickUpItem);
        gGame.unkB4[0] = 0;
        return 1;
    }
    return 0;
}
