// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | menus > inventory map and files > item_pickup_prompt_f2.c */
/* The question "pick this item up?" on the item screen. It is part of GAME.BIN, the program that holds the game
   proper.
   Games: File 2 only.
   Versions: Japanese. */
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

/* update_item_prompt: the question "pick this item up?" that comes up when the player's bag is open on an item
   lying in the room.

   What the player sees: the item screen with the found item waiting. The player either takes it into a slot or
   backs out, and the item stays on the floor.
   When the game runs it: the item screen calls it with mode 0 every frame while the question is up, and with mode 1
   once, when the player has chosen to take the item.
   In: o, the player's character; mode, 0 or 1 as above.
   Out, mode 0: 1 when the player backed out (the question is over), 0 while it is still up.
   Out, mode 1: always 1; the item has been taken.

   It keeps two bytes in gGame: pickUpStep, the question's stage, and pickUpAnswer, which take sound to play.
   File 1's copy is in menu_sprite_packets_f1.c; it differs only in where those two bytes are kept.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 update_item_prompt(DrawObjFull *o, s32 mode) {
    s32 item;
    u8 picked;
    s32 flags;

    switch (mode) {
    case 0:
        /* A call to an empty function (it has no name yet); the game still makes it. */
        func_005C3950(o, 0);
        /* gGame.pickUpStep is the question's stage. While it is under 2, the player's own buttons count: the cancel
           button (the same button as "run"), pressed without the confirm button, backs out. Backing out tells the
           other players, by network message 2, that this item is free again. */
        if (gGame.pickUpStep < 2) {
            flags = o->ctrl.pressed;
            if (!(flags & CTRL_CONFIRM)) {
                if (flags & CTRL_RUN) {
                    clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                    return 1;
                }
                return 0;
            }
        }
        /* The menu's own reading of the buttons (D_00723EA0 is gMenu.pressed under its older name) also has the
           cancel button: back out the same way. */
        if (D_00723EA0[0] & CTRL_MENU_CANCEL) {
            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            return 1;
        }
        break;
    case 1:
        /* A sound for the take: sound 5 when gGame.pickUpAnswer is 1, else sound 8 (what each sounds like is not
           known yet). */
        if (gGame.pickUpAnswer == 1) {
            play_bank_sound_default(5, 0);
        } else {
            play_bank_sound_default(8, 0);
        }
        /* Take the item into the slot the cursor is on. If that slot held another item and still holds it afterwards
           (the swap did not happen), tell the others that item is free. Then free the found item's claim too, and
           put the question's stage back to 0: the question is over. */
        picked = o->items[gItemCursor[0]];
        item = picked;
        Item_TakeConfirmed(o, picked);
        if (item != 0 && item == o->items[gItemCursor[0]]) {
            clear_answer_and_send_item_message(o, 2, item);
        }
        clear_answer_and_send_item_message(o, 2, o->pickUpItem);
        gGame.pickUpStep = 0;
        return 1;
    }
    return 0;
}
