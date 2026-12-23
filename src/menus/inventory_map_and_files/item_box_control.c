// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_box_control.c */
/* GAME.BIN: the item box's controls: the items of a bag, and those of a character while it is open. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "engine_sound_decls.h"
#include "uiscreen.h"
#include "item_screen_control.h"
#include "item_box_control.h"
#include "enums/character.h"

/* The steps of the box screen (gUiScreen->step). */
enum {
    BOXSTEP_START,
    BOXSTEP_ACTION,     /* an action is chosen from the list */
    BOXSTEP_COMBINE,    /* the item to combine with is chosen */
    BOXSTEP_HAND_OVER,
    BOXSTEP_USE,
    BOXSTEP_MESSAGE,
    BOXSTEP_CONFIRM,    /* a question */
    BOXSTEP_AGAIN,
    BOXSTEP_SWAP,       /* the item to swap with is chosen */
    BOXSTEP_STORE,      /* the item to put into Alyssa's bag is chosen */
    BOXSTEP_MOVE
};

/* The first slot of row n of a bag that has three rows of nine. */
#define BAG_ROW(n) ((n) * 9 + 1)

/* Whether the box's cursor is on nothing, in a bag that has rows. */
#define IS_ON_EMPTY_ROW(c, menu) \
    ((c)->character == CHARACTER_CINDY && (menu)->partStep == 3 && gItemCellA[0]->present == 0)

/* Leaves the choice of a carried item. */
#define BACK_TO_ROWS(menu)                                                      \
    start_item_selection();                                                     \
    gUiScreen->step = BOXSTEP_AGAIN;                                            \
    place_inventory_cursor((menu)->boxRow, &(menu)->boxRow, gUiScreen->sel, 0, 0)

/* Returns the index of the first empty slot of one group in an actor's extra item bytes, or -1 when the group is
   full: groups 0 to 2 have three slots each (from 1, 10 and 19), group 3 is the single slot 28.
   Both games. */
/* match: the group number arrives in the second parameter, which then walks the slots, as in the original; the
   original's default path would read the number as an address. */
static s32 find_free_extra_item_slot(DrawObjFull *o, u8 *group) {
    u8 *slots;
    s32 i;
    s32 first;

    first = 0;
    slots = o->extraItems;
    switch ((s32)group) {
    case 0:
        group = slots + 1;
        first = 1;
        break;
    case 1:
        group = slots + 10;
        first = 10;
        break;
    case 2:
        group = slots + 0x13;
        first = 0x13;
        break;
    case 3:
        return slots[0x1C] == 0 ? 0x1C : -1;
    }
    for (i = 0; i < 3; group++, i++) {
        if (*group == 0) {
            return i + first;
        }
    }
    return -1;
}

/* Runs the item box, a frame: a bag's items with the actions for each (gItemActionLists), and the carried items one is
   combined with, swapped with, stored from or moved to. `cell` is the cell the cursor is on. Returns 1 while the box
   stays, 0 when it is to close.
   Both games. */
s32 ItemMenu_RunBox(InvCell *cell) {
    u8 what;
    UiScreen *menu;
    DrawObjFull *c;
    u8 *list;
    InvCell *mineCell;
    s32 n;
    InvCell *bagCell;
    s32 row;
    s32 first;
    u8 *p;
    s32 ran;
    s32 free;
    s32 kind;
    s16 mine;
    s16 other;

    set_font_square_size(18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(154, 330);
    menu = &gMenu;
    c = &gPlayers[gUiScreen->sel];
    switch (gUiScreen->step) {
    case BOXSTEP_START:
        gUiScreen->step++;
        gUiScreen->unk303C = 0;
        if (IS_ON_EMPTY_ROW(c, menu)) {
            gUiScreen->unk303C = 3;
        }
        gItemChoice[0] = gUiScreen->unk303C;
        break;
    case BOXSTEP_ACTION:
        n = 0;
        list = gItemActionLists[gItemPopupKind[0]];
        for (p = list; *p != 0xFF; p++) {
            n++;
        }
        what = list[(s32)gUiScreen->unk303C];
        if (IS_ON_EMPTY_ROW(c, menu)) {
            gUiScreen->unk303C = 3;
        } else {
            if ((menu->repeat & 2) && (s32)gUiScreen->unk303C < n - 1) {
                gUiScreen->unk303C++;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((menu->repeat & 1) && (s32)gUiScreen->unk303C > 0) {
                gUiScreen->unk303C--;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        gItemChoice[0] = gUiScreen->unk303C;
        ran = 0;
        if (menu->pad & 0x20) {
            gItemCursor.unk5 = 0;
            if (cell->present == 0 && what != 8 && what != 10) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (c->character == CHARACTER_DAVID && what == 4) {
                request_bank_zero_sound_event_zero();
                gUiScreen->step = BOXSTEP_MOVE;
                gUiScreen->unk3071 = gBoxShownRow[0];
                menu->boxItem = 0;
                gUiScreen->slot = 0;
                gBoxTargetRow[0] = 0;
                gItemPopupOpen[0] = 0;
                gBoxPickEnded[0] = 0;
                gItemCellA[0] = &gUiScreen->storage[gItemRequestRow[0] + 1];
                return 1;
            }
            if (c->character != CHARACTER_CINDY || what != 2) {
                if (c->character == CHARACTER_CINDY && what == 4) {
                    gItemCursor.target = 0;
                    gUiScreen->slot = 0;
                }
                if (what != 4 && what != 8 && what != 10 && what != 9) {
                    ran = run_item_action_handler(what, c, &c->extraItems[gUiScreen->unk306B]);
                }
            }
            if (what != 8 && what != 10) {
                request_bank_zero_sound_event_zero();
            } else {
                gItemPopupOpen[0] = 0;
                request_bank_zero_sound_event_four();
            }
            gUiScreen->unk3044 = 2;
            switch (what) {
            case 0:
            case 1:
                clear_item_message();
                break;
            case 3:
                clear_item_message();
                gUiScreen->step = BOXSTEP_USE;
                break;
            case 4:
                clear_item_message();
                gUiScreen->step = BOXSTEP_COMBINE;
                gUiScreen->unk303A = 0;
                gUiScreen->slot = 0;
                break;
            case 2:
                clear_item_message();
                if (cell->flags & 4) {
                    gItemCursor.target = 0;
                    gItemCursor.unk5 = 0;
                }
                if (c->character == CHARACTER_ALYSSA) {
                    ran = run_item_action_handler(what, c, &c->extraItems[gUiScreen->unk306B]);
                } else if (c->character != CHARACTER_CINDY) {
                    ran = run_item_action_handler(2, c, &c->extraItems[menu->boxRow + 1]);
                } else {
                    ran = run_item_action_handler(2, c, &c->extraItems[BAG_ROW(menu->boxRow)]);
                }
                break;
            case 5:
                gUiScreen->unk3046 = 120;
                gItemModelShown[0] = 1;
                break;
            case 6:
                clear_item_message();
                gUiScreen->step = BOXSTEP_HAND_OVER;
                break;
            case 8:
                clear_item_message();
                gUiScreen->step = BOXSTEP_SWAP;
                gUiScreen->unk3071 = gBoxShownRow[0];
                menu->boxItem = 0;
                break;
            case 9:
                clear_item_message();
                gItemCursor.unk5 = 0;
                gItemCursor.target = 1;
                run_item_action_handler(2, c, &c->extraItems[BAG_ROW(menu->boxRow)]);
                request_bank_zero_sound_event_zero();
                gUiScreen->unk3044 = 0;
                gUiScreen->step = BOXSTEP_START;
                goto close;
            case 10:
                clear_item_message();
                gUiScreen->step = BOXSTEP_STORE;
                gUiScreen->unk3071 = gBoxShownRow[0];
                menu->boxItem = 0;
                break;
            }
        }
        if (menu->pad & 0x10) {
            clear_item_message();
            gUiScreen->unk3046 = 0;
            if (gMenu.sel == 14) {
                gBoxPickEnded[0] = 1;
            }
            menu->partStep--;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (ran == 1) {
            goto close;
        }
        break;
    case BOXSTEP_COMBINE:
        if (move_bounded_byte_cursor(menu, &gUiScreen->slot, gUiScreen->itemCursor[gUiScreen->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(gUiScreen->slot, &gUiScreen->slot, gUiScreen->sel, 0, 1);
        if (c->character == CHARACTER_CINDY) {
            gItemCellB[0] = &gUiScreen->storage[BAG_ROW(gUiScreen->slot)];
        } else {
            gItemCellB[0] = &gUiScreen->items[gUiScreen->sel][gUiScreen->slot];
        }
        if (menu->pad & 0x10) {
            gUiScreen->step = BOXSTEP_ACTION;
            gItemMessageShown[0] = 0;
            request_bank_zero_sound_event_one();
            break;
        }
        if (cell->present != 0 && (menu->pad & 0x20)) {
            gItemCursor.unk5 = 0;
            if (c->character == CHARACTER_CINDY) {
                gItemCursor.target = BAG_ROW(gUiScreen->slot);
                row = menu->boxRow * 9;
                first = row + 1;
                if (gItemCursor.target == first) {
                    if (gItemCursor.target != 28 && row + 2 != 28 && c->extraItems[28] != 0) {
                        request_bank_zero_sound_event_three();
                    } else {
                        combine_selected_items(c, &c->extraItems[row + 2]);
                    }
                } else {
                    if (gItemCursor.target != 28 && first != 28 && c->extraItems[28] != 0) {
                        request_bank_zero_sound_event_three();
                    } else {
                        combine_selected_items(c, &c->extraItems[first]);
                    }
                }
                gItemMessageShown[0] = 0;
                gItemsCombined[0] = 1;
                gUiScreen->unk3044 = 2;
                gUiScreen->step = BOXSTEP_ACTION;
                gUiScreen->unk3044 = 0;
                gUiScreen->step = BOXSTEP_START;
                goto close;
            }
            gItemCursor.target = gUiScreen->slot;
            gItemMessageShown[0] = 0;
            gItemsCombined[0] = 1;
            gUiScreen->unk3044 = 2;
            gUiScreen->step = BOXSTEP_ACTION;
        }
        if (c->character != CHARACTER_CINDY && c->character != CHARACTER_DAVID) {
            if (run_item_action_handler(4, c, &c->extraItems[0]) == 1) {
                gUiScreen->unk3044 = 0;
                gUiScreen->step = BOXSTEP_START;
                goto close;
            }
        }
        break;
    case BOXSTEP_HAND_OVER:
        if (c->act[0] != 1 || c->act[1] == 0x25) {
            gUiScreen->step = BOXSTEP_ACTION;
            gUiScreen->unk3044 = 0;
            gUiScreen->step = BOXSTEP_START;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(14));
        break;
    case BOXSTEP_USE:
        if (run_item_action_handler(3, c, &c->extraItems[gUiScreen->unk306B])) {
            gUiScreen->step = BOXSTEP_ACTION;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(15));
        break;
    case BOXSTEP_MESSAGE:
        if (menu->pad & 0x10) {
            gUiScreen->step = BOXSTEP_ACTION;
            request_bank_zero_sound_event_one();
        }
        break;
    case BOXSTEP_CONFIRM:
        if (gUiScreen->unk303F == 11) {
            if ((menu->repeat & 1) && gUiScreen->unk303D == 1) {
                gUiScreen->unk303D = 0;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((menu->repeat & 2) && gUiScreen->unk303D == 0) {
                gUiScreen->unk303D = 1;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        if (menu->pad & 0x20) {
            if (gUiScreen->unk303F == 11) {
                gItemCursor.unk5 = 0;
                gItemCursor.target = gUiScreen->unk303D;
                run_item_action_handler(2, c, &c->extraItems[gUiScreen->unk3071 + 1]);
            } else {
                run_item_action_handler(2, c, &c->items[gItemCursor.item]);
            }
            request_bank_zero_sound_event_zero();
            gUiScreen->unk3048 = 1;
            if (gUiScreen->unk303D == 0) {
                gUiScreen->step++;
            }
            gItemCursor.depth = 1;
        } else if (menu->pad & 0x10) {
            request_bank_zero_sound_event_one();
            gUiScreen->step++;
            gItemCursor.depth = 1;
        }
        break;
    case BOXSTEP_AGAIN:
        gItemPopupOpen[0] = 1;
        gUiScreen->step = BOXSTEP_ACTION;
        break;
    case BOXSTEP_SWAP:
        end_item_selection();
        move_item_cursor(menu, gUiScreen->itemCursor[gUiScreen->sel], &menu->boxItem);
        place_inventory_cursor(menu->boxItem, &menu->boxItem, gUiScreen->sel, 0, 0);
        gItemCellA[0] = &gUiScreen->items[gUiScreen->sel][menu->boxItem];
        gItemCellB[0] = &gUiScreen->storage[menu->boxRow + 1];
        if (menu->pad & 0x20) {
            mine = c->items[menu->boxItem];
            other = c->extraItems[menu->boxRow + 1];
            if (mine != 0 && mine == c->handItem) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (mine == 0 && other == 0) {
                start_item_selection();
                request_bank_zero_sound_event_one();
            } else {
                c->items[menu->boxItem] = other;
                c->extraItems[menu->boxRow + 1] = mine;
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            }
        done:
            clear_item_message();
            gUiScreen->unk3046 = 0;
            menu->partStep = 0;
            menu->boxRow = 0;
            end_item_selection();
            gUiScreen->unk306E = 0;
            return 1;
        }
        if (menu->pad & 0x10) {
            request_bank_zero_sound_event_one();
        back:
            start_item_selection();
            clear_item_message();
            gUiScreen->unk3046 = 0;
            menu->partStep--;
            gItemCellA[0] = &gUiScreen->storage[menu->boxRow + 1];
            gItemCellB[0] = NULL;
            return 0;
        }
        break;
    case BOXSTEP_STORE:
        end_item_selection();
        move_item_cursor(menu, gUiScreen->itemCursor[gUiScreen->sel], &menu->boxItem);
        place_inventory_cursor(menu->boxItem, &menu->boxItem, gUiScreen->sel, 0, 0);
        if (menu->pad & 0x20) {
            mine = c->items[menu->boxItem];
            if (mine == 0) {
                other = c->extraItems[BAG_ROW(menu->boxRow)];
                if (other == 0) {
                    request_bank_zero_sound_event_three();
                } else {
                    c->items[menu->boxItem] = other;
                    c->extraItems[BAG_ROW(menu->boxRow)] = 0;
                    Char_TidyItems(c);
                    request_bank_zero_sound_event_zero();
                }
                goto done;
            }
            mineCell = &gUiScreen->items[gUiScreen->sel][menu->boxItem];
            if (mineCell->content < 300 || mineCell->content > 302) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            switch (mineCell->content) {
            case 300:
                kind = 0;
                break;
            case 301:
                kind = 1;
                break;
            case 302:
                kind = 2;
                break;
            default:
                request_bank_zero_sound_event_three();
                return 1;
            }
            free = find_free_extra_item_slot(c, (u8 *)kind);
            if (free == -1) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            row = menu->boxRow * 9;
            other = c->extraItems[row + 1];
            if (mine == 0 && other == 0) {
                BACK_TO_ROWS(menu);
                request_bank_zero_sound_event_one();
                return 1;
            }
            if (other == 0) {
                c->items[menu->boxItem] = other;
                c->extraItems[free] = mine;
                BACK_TO_ROWS(menu);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
                return 1;
            }
            bagCell = &gUiScreen->storage[row + 1];
            if (bagCell->content == mineCell->content) {
                c->items[menu->boxItem] = 0;
                c->extraItems[free] = mine;
                BACK_TO_ROWS(menu);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            } else {
                request_bank_zero_sound_event_three();
                return 1;
            }
        }
        if (menu->pad & 0x10) {
            BACK_TO_ROWS(menu);
            request_bank_zero_sound_event_one();
        }
        break;
    case BOXSTEP_MOVE:
        end_item_selection();
        gBoxPickEnded[0] = 0;
        if (move_bounded_byte_cursor(menu, &gUiScreen->slot, gUiScreen->itemCursor[gUiScreen->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(gUiScreen->slot, &gUiScreen->slot, gUiScreen->sel, 0, 1);
        gItemCellA[0] = &gUiScreen->items[gUiScreen->sel][gUiScreen->slot];
        gItemCellB[0] = &gUiScreen->storage[menu->boxRow + 1];
        if (menu->pad & 0x20) {
            gItemCursor.target = gUiScreen->slot;
            run_item_action_handler(4, c, &c->extraItems[menu->boxRow + 1]);
            gItemMessageShown[0] = 0;
            gBoxTargetRow[0] = 0;
            gItemCellB[0] = NULL;
            gItemCellA[0] = &gUiScreen->storage[0];
            goto done;
        }
        if (menu->pad & 0x10) {
            request_bank_zero_sound_event_one();
            gItemMessageShown[0] = 0;
            gBoxTargetRow[0] = 0;
            gItemCellB[0] = NULL;
            gItemCellA[0] = &gUiScreen->storage[0];
            goto back;
        }
        break;
    }
    return 1;
close:
    gItemMessageShown[0] = 0;
    clear_item_message();
    gUiScreen->unk1 = 0;
    gUiScreen->unk3046 = 0;
    return 0;
}
