/* FILE 1 ONLY | game > items > item actions > menu_run_pick_up_question_f1.c */
/* The question File 1 asks before an item is picked up. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "menu_run_pick_up_question_f1_decls.h"
#include "ctrl_bits.h"
#include "enums/character.h"
#include "enums/item_id.h"

/* Runs the question that comes up when a character reaches for an item, one frame at a time. Confirm takes the item
   into the pocket the cursor is on, Run (the button that goes back) leaves it. When another player or an NPC is holding
   the item out, it is refused as soon as they stop holding it out.
   With the cursor past the four pockets, the item goes into a character's own bag: any free place of Yoko's bag (4), or
   the free place of Cindy's herb case for that herb (3 each of green, blue and red); a full bag, or anything but a herb
   for Cindy, refuses it.
   In: o, the character; blocked, not 0 while it may not answer. Out: 1 when the question is over, 0 while it is up.
   Runs while a character picks something up (the pick-up steps call it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Menu_RunPickUpQuestion(DrawObjFull *o, s32 blocked) {
    s32 i;
    s32 owner;
    u8 holder;
    DrawObjFull *npc;
    u16 itemId;
    u8 slot;

    is_session_submode_1_or_2(); /* its answer is not used; the original calls it all the same */
    Menu_Open(0, o->kind);
    if (func_006AC490() == 0) {
        return 0;
    }
    if (MenuPage_GetIndex() == 1) {
        if (o->ctrl.pressed & CTRL_RUN) {
            close_status_menu();
            return 1;
        }
        return 0;
    }
    if (gGame.busyPlayer == gGame.playerNo + 1 && o->motionKind != 9 && (o->ctrl.pressed & 0xF30) == 0x200) {
        close_status_menu();
        Menu_Open(1, o->kind);
        return 0;
    }
    /* match: a switch with one case; an if gives the same instructions but puts the 0 it returns in the delay slot. */
    switch (blocked) {
    case 0:
        ItemPosition_Record(o, o->pickUpItem);
        func_005C3950(o, 0);
        if (gGame.pickUpStep < 2) {
            if (!(o->ctrl.pressed & CTRL_CONFIRM)) {
                if (o->ctrl.pressed & CTRL_RUN) {
                    clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                    close_status_menu();
                    return 1;
                }
                return 0;
            }
        }
        if (gGame.pickUpStep != 0) {
            if (gGame.pickUpStep < 2) {
                gGame.pickUpStep++;
                return 0;
            }
            owner = (u8)gRoomItems[o->pickUpItem].owner;
            if (owner != 0) {
                /* match: tested as a word, then used as a byte; one byte variable is an instruction shorter. */
                holder = owner;
                /* 1 to 4: a player's number + 1; from 5: an NPC's model number + 5. They hold it out
                   in step 0x24 of action 1 (using the item in hand). */
                if (holder < 5) {
                    if (gPlayers[holder - 1].act[0] != 1 || gPlayers[holder - 1].act[1] != 0x24) {
                        clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                        close_status_menu();
                        return 1;
                    }
                } else {
                    npc = Npc_FindByModel(holder - 5);
                    if (npc == NULL) {
                        clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                        close_status_menu();
                        return 1;
                    }
                    if (npc->act[0] != 1 || npc->act[1] != 0x24) {
                        clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                        close_status_menu();
                        return 1;
                    }
                }
            }
            if (o->ctrl.pressed & CTRL_RUN) {
                clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                close_status_menu();
                return 1;
            }
            if (!(o->ctrl.pressed & CTRL_CONFIRM)) {
                return 0;
            }
            if (gGame.pickUpAnswer == 1) {
                play_bank_sound_default(5, 0);
            } else {
                play_bank_sound_default(8, 0);
            }
        }
        if (gItemCursor[0] < 4) {
            Item_TakeConfirmed(o, o->items[gItemCursor[0]]);
        } else {
            if (o->character == CHARACTER_YOKO) {
                for (i = 0; i < 4; i++) {
                    slot = o->extraItems[1 + i];
                    if (slot == 0) {
                        Item_TakeConfirmed(o, slot);
                        break;
                    }
                }
                if (i == 4) {
                    clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                }
            }
            if (o->character == CHARACTER_CINDY) {
                itemId = gRoomItems[o->pickUpItem].itemId;
                if (itemId >= ITEM_GREEN_HERB && itemId <= ITEM_RED_HERB) {
                    switch (itemId) {
                    case ITEM_GREEN_HERB:
                        for (i = 0; i < 3; i++) {
                            slot = o->extraItems[1 + i];
                            if (slot == 0) {
                                Item_TakeConfirmed(o, slot);
                                break;
                            }
                        }
                        if (i == 3) {
                            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                        }
                        break;
                    case ITEM_BLUE_HERB:
                        for (i = 0; i < 3; i++) {
                            slot = o->extraItems[10 + i];
                            if (slot == 0) {
                                Item_TakeConfirmed(o, slot);
                                break;
                            }
                        }
                        if (i == 3) {
                            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                        }
                        break;
                    case ITEM_RED_HERB:
                        for (i = 0; i < 3; i++) {
                            slot = o->extraItems[19 + i];
                            if (slot == 0) {
                                Item_TakeConfirmed(o, slot);
                                break;
                            }
                        }
                        if (i == 3) {
                            clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                        }
                        break;
                    }
                } else {
                    clear_answer_and_send_item_message(o, 2, o->pickUpItem);
                }
            }
        }
        gGame.pickUpStep = 0;
        close_status_menu();
        return 1;
    }
    return 0;
}
