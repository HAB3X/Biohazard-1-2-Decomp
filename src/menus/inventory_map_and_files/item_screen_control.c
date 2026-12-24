// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_screen_control.c */
/* GAME.BIN: the item screen's controls. */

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

/* From the last of a character's own items goes on to its bag; three characters have none that can be chosen from.
   Both games. */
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

/* Moves between the two answers of a question, or runs the one chosen; leaves the function.
   Both games. */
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

/* Runs the item screen over a character's items, a frame: the cursor, and the step the screen is at (gUiScreen->step).
   `cell` is the cell the cursor is on. Returns 1 while the screen stays, 0 when it is to close.
   Both games. */
/* match: the gotos join the ends of the steps where the game joins them. */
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

    set_font_square_size(18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(154, 330);
    menu = &gMenu;
    c = &gPlayers[gUiScreen->sel];
    ran = 0;
    switch (gItemCursor.depth) {
    case 0:
        return 0;
    case 1:
        if (gMenu.listKind == 15) {
            ASK_WHICH_ANSWER();
        }
        if (gMenu.listKind == 17) {
#ifdef VERSION_F2
            ASK_WHICH_ANSWER();
#else
            return run_item_confirm_screen_a(menu, (Choice *)cell);
#endif
        }
        if (gMenu.listKind == 16) {
            return run_room_item_take_request(menu, (Choice *)cell);
        }
        ItemMenu_MoveCursor(c, 1);
        gItemChoice[0] = gItemCursor.action;
        break;
    case 2:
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
            ItemMenu_MoveCursor(c, (u8)(gItemCursor.kinds[gItemCursor.action] + 2));
        }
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
    gItemMessageShown[0] = 0;
    switch (gUiScreen->step) {
    case 0:
        clear_item_message();
        gUiScreen->unk3046 = 0;
        gUiScreen->step++;
        break;
    case 1:
        gUiScreen->actionRow = gItemCursor.action;
        gItemChoice[0] = gUiScreen->actionRow;
        if (cell->present != 0 && (menu->pressed & 0x20)) {
            if (gItemCursor.kinds[gItemCursor.action] == 6 && Char_ItemActionBlocked(c, 6) != 0) {
                request_bank_zero_sound_event_three();
                return 1;
            }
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
            switch (gItemCursor.kinds[gItemCursor.action]) {
            case 0:
            case 1:
                clear_item_message();
                break;
            case 3:
                clear_item_message();
                gUiScreen->step = 4;
                break;
            case 4:
                clear_item_message();
                gUiScreen->step = 2;
                gUiScreen->unk303A = gItemCursor.depth;
                gItemCursor.target = 0;
                break;
            case 2:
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
                gItemModelShown[0] = 1;
                gUiScreen->unk3046 = 120;
                break;
            case 6:
                clear_item_message();
                gUiScreen->step = 3;
                break;
            case 8:
                request_bank_zero_sound_event_zero();
                break;
            }
            return 1;
        }
        if (menu->pressed & 0x10) {
            gItemMessageShown[0] = 0;
            clear_item_message();
            gUiScreen->unk1 = 0;
            gUiScreen->unk3046 = 0;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (ran == 1) {
            goto close;
        }
        break;
    case 2:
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
        place_inventory_cursor(gItemCursor.target, &gUiScreen->slot, gUiScreen->sel, 0, 1);
        if (gItemCursor.target < 4) {
            gItemCellB[0] = &gUiScreen->items[gUiScreen->sel][gUiScreen->slot];
        } else {
            gItemCellB[0] = &gUiScreen->storage[gUiScreen->slot - 4];
        }
        if (gItemCursor.target >= 4 && c->character >= CHARACTER_YOKO) {
            if (menu->pressed & 0x20) {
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
#ifdef VERSION_F2
                    goto close;
#else
                    return 1;
#endif
                }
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
            if (c->motionKind == 0x1C) {
                gUiScreen->step = 4;
            } else {
                gUiScreen->step = 8;
            }
            goto close;
        }
        if (menu->pressed & 0x10) {
            gUiScreen->step = 1;
        }
        if (gUiScreen->unk303A != gItemCursor.depth) {
            gUiScreen->step = 1;
        }
        break;
    case 3:
        if (ran == 1 || c->act[0] != 1 || c->act[1] != 0x24) {
            gUiScreen->step = 1;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(14));
        break;
    case 4:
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
        if (menu->pressed & 0x10) {
            gUiScreen->step = 1;
            request_bank_zero_sound_event_one();
        }
        break;
    case 6:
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
        gUiScreen->step = 1;
        break;
    case 8:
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
close:
    gItemMessageShown[0] = 0;
    clear_item_message();
    gUiScreen->unk1 = 0;
    gUiScreen->unk3046 = 0;
    return 0;
}
