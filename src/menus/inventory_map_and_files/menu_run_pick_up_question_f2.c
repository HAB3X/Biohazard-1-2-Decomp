// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > menu_run_pick_up_question_f2.c */
/* File 2's question whether an item is taken. */

#include "common.h"
#include "menu_run_pick_up_question_f2.h"
#include "ctrl_bits.h"
#include "enums/character.h"
#include "enums/item_id.h"

/* Where the extra places begin in extraItems: Yoko's bag, and Cindy's herb case with a row for each herb. */
#define BAG_FIRST 1
#define BAG_SIZE 4
#define HERB_ROW(row) (1 + (row) * 9)
#define HERB_ROW_SIZE 3

/* The action step of someone who holds an item out to another. */
#define STEP_HOLD_OUT_ITEM 0x24

/* Puts the item into the first empty one of `count` extra places, or refuses it when they are all taken.
   File 2 only. */
static inline void take_into_extra(DrawObjFull *o, s32 first, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (o->extraItems[first + i] == 0) {
            Item_TakeConfirmed(o, o->extraItems[first + i]); /* 0: no carried item is given up for it */
            break;
        }
    }
    if (i == count) {
        clear_answer_and_send_item_message(o, 2, o->pickUpItem);
    }
}

/* Runs the question whether our player takes the item it reached for, once a frame while the menu shows it. Yes takes
   it into the place the cursor is on (one of the four pockets, in exchange for what is there), or, with the cursor
   past those, into Yoko's bag or the row of Cindy's herb case for that herb; no, or no free place, leaves it. An item
   that someone else holds out is asked for twice, and lost when that one stops holding it out.
   Returns 1 when the question is over.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Menu_RunPickUpQuestion(DrawObjFull *o) {
    s32 item;
    s32 who;
    Npc *n;

    Menu_Open(0, o->kind);
    if (func_006AC490() == 0) {
        goto refuse;
    }
    ItemPosition_Record(o, o->pickUpItem);
    func_005C3950(o, 0);
    if (D_0048C014[0] < 2 && !(o->ctrl.pressed & CTRL_CONFIRM)) {
        if (o->ctrl.pressed & CTRL_MENU_CANCEL) {
            goto refuse;
        }
        return 0;
    }
    if (D_0048C014[0] != 0) {
        if (D_0048C014[0] < 2) {
            D_0048C014[0]++;
            return 0;
        }
        /* match: the owner's low byte, widened and cut down again at each use; as a u8, 1 instruction fewer. */
        who = (u8)gRoomItems[o->pickUpItem].owner;
        if (who != 0) {
            if ((u8)who < 5) {
                if ((&gPlayers[-1])[(u8)who].act[0] != 1 || (&gPlayers[-1])[(u8)who].act[1] != STEP_HOLD_OUT_ITEM) {
                    goto refuse;
                }
            } else {
                n = Npc_FindByModel((u8)who - 5);
                if (n == NULL || n->act[0] != 1 || n->act[1] != STEP_HOLD_OUT_ITEM) {
                    goto refuse;
                }
            }
        }
        if (o->ctrl.pressed & CTRL_MENU_CANCEL) {
            goto refuse;
        }
        if (!(o->ctrl.pressed & CTRL_CONFIRM)) {
            return 0;
        }
        if (D_0048C015[0] == 1) {
            play_bank_sound_default(5, 0);
        } else {
            play_bank_sound_default(8, 0);
        }
    }
    if (gItemCursor[0] < 4) {
        Item_TakeConfirmed(o, o->items[gItemCursor[0]]);
    } else {
        if (o->character == CHARACTER_YOKO) {
            take_into_extra(o, BAG_FIRST, BAG_SIZE);
        }
        if (o->character == CHARACTER_CINDY) {
            item = o->pickUpItem;
            if (gRoomItems[item].itemId >= ITEM_GREEN_HERB && gRoomItems[item].itemId <= ITEM_RED_HERB) {
                switch (gRoomItems[item].itemId) {
                case ITEM_GREEN_HERB:
                    take_into_extra(o, HERB_ROW(0), HERB_ROW_SIZE);
                    break;
                case ITEM_BLUE_HERB:
                    take_into_extra(o, HERB_ROW(1), HERB_ROW_SIZE);
                    break;
                case ITEM_RED_HERB:
                    take_into_extra(o, HERB_ROW(2), HERB_ROW_SIZE);
                    break;
                }
            } else {
                clear_answer_and_send_item_message(o, 2, item);
            }
        }
    }
    D_0048C014[0] = 0;
    close_status_menu();
    return 1;
refuse:
    clear_answer_and_send_item_message(o, 2, o->pickUpItem);
    close_status_menu();
    return 1;
}
