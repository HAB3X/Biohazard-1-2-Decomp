// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_screen_control.c */
/* GAME.BIN: the box of actions that opens on a carried item on the item page of the in-game menu (ItemMenu_RunScreen),
   and two macros it uses. The same box for an item in a bag is ItemMenu_RunBox (item_menu_control.c). Words: a "cell"
   is one square of the item grid. The buttons come from gMenu's pressed bits: 1 up, 2 down, 0x10 cancel, 0x20 confirm
   (ctrl_bits.h's CTRL_MENU_UP, CTRL_MENU_DOWN, CTRL_MENU_CANCEL and CTRL_CONFIRM).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "engine_sound_decls.h"
#include "uiscreen.h"
#include "item_screen_control.h"
#include "enums/character.h"
#include "enums/item_id.h"

/* Down from the last carried item (place 2 or 3) moves the cursor on to the bag (place 4), with the cursor sound.
   Alyssa, David and Jim skip this: their bags cannot be chosen here. */
#define GO_TO_BAG(from)                                                     \
    switch (c->character) {                                                 \
    case CHARACTER_ALYSSA:                                                  \
    case CHARACTER_DAVID:                                                   \
    case CHARACTER_JIM:                                                     \
        break;                                                              \
    default:                                                                \
        if (gItemCursor.target >= 2 && (from) == gItemCursor.target) {      \
            gItemCursor.target = 4;                                         \
            request_bank_zero_sound_event_two();                            \
        }                                                                   \
        break;                                                              \
    }

/* A question with two answers: up picks the first, down the second (with the cursor sound); else the chosen answer's
   screen runs this frame. It leaves the function. */
#define ASK_WHICH_ANSWER()                                              \
    if ((menu->pressed & 1) && gItemChoice[0] != 0) {                          \
        request_bank_zero_sound_event_two();                            \
        gItemChoice[0] = 0;                                                \
        return 1;                                                       \
    }                                                                   \
    if ((menu->pressed & 2) && gItemChoice[0] == 0) {                          \
        request_bank_zero_sound_event_two();                            \
        gItemChoice[0] = 1;                                                \
        return 1;                                                       \
    }                                                                   \
    if (gItemChoice[0] == 0) {                                             \
        return run_item_confirm_screen_a(menu, (Choice *)cell);         \
    }                                                                   \
    return run_item_confirm_screen_b(menu, (Choice *)cell)

/* Runs the box of actions on one of a character's carried items: the player moves over the actions, chooses one and, to
   combine, picks the other item. It runs every frame while the box is open (ItemMenu_Run calls it); you see the cursor
   move and the help line at the bottom of the screen. In: cell, the cell the cursor is on. Out: 1 while the box stays
   open, 0 when it closes. Name: worked out from what it does.

   The kinds of action (gItemCursor.kinds): 1 equip, 2 use, 3 reload, 4 combine, 5 examine, 6 offer (hand over); 7 and 8
   are not known yet. Kind k's help line is text k - 1 of get_inventory_action_help_text_unchecked, which is how the
   kinds are known.

   It works in two parts. First, by how many lists are open (gItemCursor.depth): 0 none (the box closes), 1 the list of
   actions or a question, 2 the list an action opens. Then, by the screen's step (gUiScreen->step), the same steps as
   ItemMenu_RunBox's BOXSTEP_ names:
     0 START      clear the help line, go to 1
     1 ACTION     confirm runs the chosen action and goes to its step; cancel closes the box
     2 COMBINE    pick the other item, or a place in Yoko's or Cindy's bag
     3 HAND_OVER  "offering the item" shows until the offer ends
     4 RELOAD     "reloading" shows until the reload ends
     5 MESSAGE    wait for cancel
     6 CONFIRM    a question; confirm uses the item
     7 AGAIN      back to 1
     8            close the list of actions
   A step that ends with "goto close" clears the help line and closes the box.

   How the games differ: list 17 is a two-answer question in File 2; File 1 goes straight to its first answer. When Yoko
   puts an item in her bag, File 2 closes the box; File 1 keeps it open.

   match: the jumps (goto) join the ends of the steps where the game joins them.

   Games: Both games.
   Versions: Japanese. */
s32 ItemMenu_RunScreen(InvCell *cell) {
    Menu *menu;
    DrawObjFull *c;
    s32 before;
    s32 i;
    s32 found;
    u8 kind;
    u8 item;
    s32 ran;
    s32 was;

    /* Set up the help line's text: letter size 18, palette 0, normal colour (0x80 is full brightness on the PS2), at x
       154, y 330 on the screen (pixels). */
    set_font_square_size(18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(154, 330);
    menu = &gMenu;
    c = &gPlayers[gUiScreen->sel];
    ran = 0;
    /* First part: by how many lists are open. */
    switch (gItemCursor.depth) {
    case 0:
        /* None: the box closes. */
        return 0;
    case 1:
        /* One: the list of actions, or a question. */
        /* List 15 is a question with two answers: up and down move between them, confirm runs the one chosen. */
        if (gMenu.listKind == 15) {
            ASK_WHICH_ANSWER();
        }
        /* List 17: the same kind of question in File 2; File 1 goes straight to the first answer's screen. */
        if (gMenu.listKind == 17) {
#ifdef VERSION_F2
            ASK_WHICH_ANSWER();
#else
            return run_item_confirm_screen_a(menu, (Choice *)cell);
#endif
        }
        /* List 16: a request to take an item (run_room_item_take_request answers it). */
        if (gMenu.listKind == 16) {
            return run_room_item_take_request(menu, (Choice *)cell);
        }
        /* Else up and down move over the actions; the answer follows the action cursor. */
        ItemMenu_MoveCursor(c, 1);
        gItemChoice[0] = gItemCursor.action;
        break;
    case 2:
        /* Two: the list an action opened. */
        /* Combine: the cursor picks the other item. Down from the last carried item goes on to the bag (place 4,
           GO_TO_BAG); up from the bag comes back to the last carried item. */
        if (gItemCursor.kinds[gItemCursor.action] == 4) {
            was = gItemCursor.target;
            if (was != 4) {
                before = was;
                move_item_cursor(menu, gUiScreen->itemCursor[gUiScreen->sel], &gItemCursor.target);
                if (menu->pressed & 2) {
                    GO_TO_BAG(was);
                }
            } else if (menu->pressed & 1) {
                gItemCursor.target = was - 1;
                request_bank_zero_sound_event_two();
            }
        } else {
            /* Any other action moves its own cursor (cursor mode: the kind plus 2). */
            ItemMenu_MoveCursor(c, (u8)(gItemCursor.kinds[gItemCursor.action] + 2));
        }
        /* An offer runs every frame until it ends (answer 1), then this list closes. For the others, cancel closes this
           list, and before step 5 the action runs every frame until it ends. */
        if (gItemCursor.kinds[gItemCursor.action] == 6) {
            ran = ItemMenu_RunSelected(c);
            if (ran == 1) {
                gItemCursor.depth--;
                request_bank_zero_sound_event_one();
            }
        } else if (menu->pressed & 0x10) {
            gItemCursor.depth--;
            clear_item_message();
            request_bank_zero_sound_event_one();
        } else if (gUiScreen->step < 5) {
            ran = ItemMenu_RunSelected(c);
            if (ran == 1) {
                gItemCursor.depth--;
            }
        }
        gItemChoice[0] = gItemCursor.action;
        break;
    }
    /* Second part: by the screen's step. First clear the "help message shown" mark for this frame. */
    gItemMessageShown[0] = 0;
    switch (gUiScreen->step) {
    case 0:
        /* START: clear the help line, go on to ACTION. */
        clear_item_message();
        gUiScreen->unk3046 = 0;
        gUiScreen->step++;
        break;
    case 1:
        /* ACTION: the answer follows the action cursor. */
        gUiScreen->actionRow = gItemCursor.action;
        gItemChoice[0] = gUiScreen->actionRow;
        /* Confirm on an item runs the chosen action. */
        if (cell->present != 0 && (menu->pressed & 0x20)) {
            /* An offer the character cannot make now gets the refusal sound. */
            if (gItemCursor.kinds[gItemCursor.action] == 6 && Char_ItemActionBlocked(c, 6) != 0) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            /* Open the action's own list and run the action now, except combine and a use on an item with flag 4 (that
               one runs below). An action that ends at once closes the list again. */
            gItemCursor.unk5 = 0;
            gItemCursor.depth++;
            kind = gItemCursor.kinds[gItemCursor.action];
            if (kind != 4 && (kind != 2 || !(cell->flags & 4))) {
                if (ItemMenu_RunSelected(c) == 1) {
                    gItemCursor.depth--;
                }
            }
            request_bank_zero_sound_event_zero();
            gUiScreen->unk3044 = 2;
            /* Then go to the action's step. */
            switch (gItemCursor.kinds[gItemCursor.action]) {
            case 0:
                /* Kinds 0 and 1 (equip): only clear the help line. */
            case 1:
                clear_item_message();
                break;
            case 3:
                /* Reload: go to RELOAD. */
                clear_item_message();
                gUiScreen->step = 4;
                break;
            case 4:
                /* Combine: go to COMBINE with the cursor on the first item. unk303A keeps the depth, so COMBINE can
                   tell when the list closes by itself. */
                clear_item_message();
                gUiScreen->step = 2;
                gUiScreen->unk303A = gItemCursor.depth;
                gItemCursor.target = 0;
                break;
            case 2:
                /* Use: an item with flag 4 is used at once on the first target, and the box closes. */
                clear_item_message();
                if (cell->flags & 4) {
                    gItemCursor.target = 0;
                    gUiScreen->questionCursor = 0;
                    gItemCursor.depth = 1;
                    run_item_action_handler(2, c, &c->items[gItemCursor.item]);
                    goto close;
                }
                break;
            case 5:
                /* Examine: show the item's model for 120 frames (4 seconds). */
                gItemModelShown[0] = 1;
                gUiScreen->unk3046 = 120;
                break;
            case 6:
                /* Offer: go to HAND_OVER. */
                clear_item_message();
                gUiScreen->step = 3;
                break;
            case 8:
                /* Kind 8: play the confirm sound again. */
                request_bank_zero_sound_event_zero();
                break;
            }
            return 1;
        }
        /* Cancel closes the box. */
        if (menu->pressed & 0x10) {
            gItemMessageShown[0] = 0;
            clear_item_message();
            gUiScreen->unk1 = 0;
            gUiScreen->unk3046 = 0;
            request_bank_zero_sound_event_one();
            return 0;
        }
        /* An action that ended in the first part (ran is 1) closes the box. */
        if (ran == 1) {
            goto close;
        }
        break;
    case 2:
        /* COMBINE: pick the other item. */
        /* On a carried item, up and down move, and down from the last one goes on to the bag. On the bag (place 4), up
           comes back. */
        if (gItemCursor.target != 4) {
            if (move_bounded_byte_cursor(menu, &gUiScreen->slot, gUiScreen->itemCursor[gUiScreen->sel]) == 1) {
                request_bank_zero_sound_event_two();
                gItemCursor.target = gUiScreen->slot;
            } else if (menu->pressed & 2) {
                /* @bug: `before` was only set when the cursor of the list below ran in this frame */
                GO_TO_BAG(before);
            }
        } else if (menu->pressed & 1) {
            gItemCursor.target--;
            request_bank_zero_sound_event_two();
        }
        /* Put the cursor there, and point gItemCellB at the other item's cell (a carried one, or the bag's). */
        place_inventory_cursor(gItemCursor.target, &gUiScreen->slot, gUiScreen->sel, 0, 1);
        if (gItemCursor.target < 4) {
            gItemCellB[0] = &gUiScreen->items[gUiScreen->sel][gUiScreen->slot];
        } else {
            gItemCellB[0] = &gUiScreen->storage[gUiScreen->slot - 4];
        }
        /* Yoko and Cindy can put the item in their bag: confirm on the bag. */
        if (gItemCursor.target >= 4 && c->character >= CHARACTER_YOKO) {
            if (menu->pressed & 0x20) {
                /* Yoko: the item in her hand cannot go in. Else it goes in the first empty slot of the four (1 to 4); a
                   full bag gets the refusal sound. */
                if (c->character == CHARACTER_YOKO) {
                    item = c->items[gItemCursor.item];
                    if (item == c->handItem) {
                        gUiScreen->step = 1;
                        clear_item_message();
                        request_bank_zero_sound_event_three();
                        return 1;
                    }
                    i = 0;
                    found = 0;
                    for (; i < 4; i++) {
                        if (c->extraItems[i + 1] == 0) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        gUiScreen->step = 1;
                        clear_item_message();
                        request_bank_zero_sound_event_three();
                        return 1;
                    }
                    /* Move it: take it from the carried items, close the gap, and tell the other players' machines
                       (online, update kind 7). */
                    c->extraItems[i + 1] = item;
                    c->items[gItemCursor.item] = 0;
                    Char_TidyItems(c);
                    mark_own_items_changed(c);
                    if (c->itemEvents != 0) {
                        Char_SendUpdate(c, 7);
                        c->itemEvents = 0;
                    }
                    gUiScreen->step = 1;
                    clear_item_message();
                    request_bank_zero_sound_event_zero();
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
                    goto close;
#else
                    return 1;
#endif
                }
                /* Cindy: the item's content (300, 301 or 302) picks the bag row it goes in (slots 1 to 3, 10 to 12 or
                   19 to 21). A full row, or any other item, gets the refusal sound
                   and the box closes. */
                switch (gUiScreen->items[gUiScreen->sel][gItemCursor.item].content) {
                case 300:
                    i = 0;
                    found = 0;
                    for (; i < 3; i++) {
                        if (c->extraItems[i + 1] == 0) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        goto full;
                    }
                /* Move it into the bag as for Yoko, and close the box. */
                put:
                    c->extraItems[i + 1] = c->items[gItemCursor.item];
                    c->items[gItemCursor.item] = 0;
                    Char_TidyItems(c);
                    mark_own_items_changed(c);
                    if (c->itemEvents != 0) {
                        Char_SendUpdate(c, 7);
                        c->itemEvents = 0;
                    }
                    gUiScreen->step = 1;
                    clear_item_message();
                    request_bank_zero_sound_event_zero();
                    goto close;
                case 301:
                    i = 9;
                    found = 0;
                    for (; i < 12; i++) {
                        if (c->extraItems[i + 1] == 0) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        goto full;
                    }
                    goto put;
                case 302:
                    i = 18;
                    found = 0;
                    for (; i < 21; i++) {
                        if (c->extraItems[i + 1] == 0) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        goto full;
                    }
                    goto put;
                default:
                full:
                    gUiScreen->step = 1;
                    clear_item_message();
                    request_bank_zero_sound_event_three();
                    break;
                }
                goto close;
            }
        } else if (menu->pressed & 0x20) {
            /* Confirm on a carried item: with the character's motion at 0x1C (one of the two RELOAD waits on) go to
               RELOAD; else go to step 8, which closes the list. */
            if (c->motionKind == 0x1C) {
                gUiScreen->step = 4;
            } else {
                gUiScreen->step = 8;
            }
            goto close;
        }
        /* Cancel, or the list closing by itself (the depth changed), goes back to ACTION. */
        if (menu->pressed & 0x10) {
            gUiScreen->step = 1;
        }
        if (gUiScreen->unk303A != gItemCursor.depth) {
            gUiScreen->step = 1;
        }
        break;
    case 3:
        /* HAND_OVER: "offering the item" (help text 14) shows while the character is in action 1, 0x24; when that ends,
           the box closes. */
        if (ran == 1 || c->act[0] != 1 || c->act[1] != 0x24) {
            gUiScreen->step = 1;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(14));
        break;
    case 4:
        /* RELOAD: "reloading" (help text 15) shows while the character is in action 1 with motion 0x17 or 0x1C. When
           the action ends (or unk5 is 0xFF) the box closes; another motion goes back to ACTION. */
        if (c->act[0] != 1 || gItemCursor.unk5 == 0xFF) {
            goto close;
        }
        if (c->motionKind != 0x17 && c->motionKind != 0x1C) {
            gUiScreen->step = 1;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(15));
        break;
    case 5:
        /* MESSAGE: wait for cancel, then back to ACTION. */
        if (menu->pressed & 0x10) {
            gUiScreen->step = 1;
            request_bank_zero_sound_event_one();
        }
        break;
    case 6:
        /* CONFIRM: confirm uses the item (handler 2) and goes on to AGAIN when the answer is the first (0); cancel goes
           on to AGAIN. Both go back to the list of actions. */
        if (menu->pressed & 0x20) {
            run_item_action_handler(2, c, &c->items[gItemCursor.item]);
            request_bank_zero_sound_event_zero();
            gUiScreen->unk3048 = 1;
            if (gUiScreen->questionCursor == 0) {
                gUiScreen->step++;
            }
            gItemCursor.depth = 1;
        } else if (menu->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            gUiScreen->step++;
            gItemCursor.depth = 1;
        }
        break;
    case 7:
        /* AGAIN: back to ACTION. */
        gUiScreen->step = 1;
        break;
    case 8:
        /* Step 8: close the list of actions. The test below never passes here (the step is 8, not under 5). */
        if (gUiScreen->step < 5) {
            if (ItemMenu_RunSelected(c) == 1) {
                gItemCursor.depth--;
            } else {
                return 1;
            }
        }
        gItemCursor.depth--;
        clear_item_message();
        return 0;
    }
    return 1;
/* Close the box: clear the help line and its marks. */
close:
    gItemMessageShown[0] = 0;
    clear_item_message();
    gUiScreen->unk1 = 0;
    gUiScreen->unk3046 = 0;
    return 0;
}
