// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_menu_control.c */
/* GAME.BIN: the buttons of the item page of the in-game menu: moving over the items a character carries and over their
   bag (the extra items some characters hold, such as Cindy's and Yoko's), and the box of actions that opens on an item
   (use, combine, hand over, swap, store and the rest). Words: a "cell" is one square of the item grid; a "part" is the
   half of the page the cursor is in (the carried items or the bag); the buttons are read from gMenu and named in
   ctrl_bits.h (CTRL_CONFIRM, CTRL_MENU_CANCEL, the CTRL_MENU_ directions and page buttons, CTRL_MENU_CLOSE).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ctrl_bits.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "item.h"
#include "engine_sound_decls.h"
#include "uiscreen.h"
#include "item_screen_control.h"
#include "item_box_control.h"
#include "item_menu_control.h"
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

/* Ends the picking of an item on the item screen.
   Name: worked out from what it does.
   Runs when the player leaves a box or a bag on the item screen (ItemMenu_Run, ItemMenu_RunBox).
   Games: Both games.
   Versions: Japanese. */
static void end_item_selection(void) {
    gItemSelecting[0] = 0;
}

/* Finds the first empty slot of one group of a character's extra items (their bag). Groups 0 to 2 have three slots each
   (from 1, 10 and 19); group 3 is the single slot 28. Out: the slot, or -1 when the group is full.
   Name: worked out from what it does.

   match: the group number arrives in the second input, which then walks the slots, as in the original.

   Runs when the player puts an item into the item box (ItemMenu_RunBox).
   Games: Both games.
   Versions: Japanese. */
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

/* Runs the box of actions on an item for one frame, while it is open on the item page: the list of what can be done
   with the item (gItemActionLists), and then, for some actions, picking the other item (to combine with, swap with,
   store into Alyssa's bag or move). In: cell, the cell the cursor is on. Out: 1 while the box stays open, 0 when it is
   to close.
     Step map (gUiScreen->step): START opens the list; ACTION moves over it and runs the chosen action; COMBINE, SWAP,
     STORE and MOVE pick the other item; HAND_OVER and USE wait for the action to end; MESSAGE waits for cancel; CONFIRM
     asks a question; AGAIN goes back to the list.
   Name: worked out from what it does.

   match: the jumps (goto) join the ends of the steps where the game joins them.

   Games: Both games.
   Versions: Japanese. */
s32 ItemMenu_RunBox(InvCell *cell) {
    u8 what;
    Menu *menu;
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
        /* START: open the list on its first action (the fourth on an empty bag row). */
        gUiScreen->step++;
        gUiScreen->actionRow = 0;
        if (IS_ON_EMPTY_ROW(c, menu)) {
            gUiScreen->actionRow = 3;
        }
        gItemChoice[0] = gUiScreen->actionRow;
        break;
    case BOXSTEP_ACTION:
        /* ACTION: count the actions, move up and down the list. */
        n = 0;
        list = gItemActionLists[gItemPopupKind[0]];
        for (p = list; *p != 0xFF; p++) {
            n++;
        }
        what = list[(s32)gUiScreen->actionRow];
        if (IS_ON_EMPTY_ROW(c, menu)) {
            gUiScreen->actionRow = 3;
        } else {
            if ((menu->repeat & 2) && (s32)gUiScreen->actionRow < n - 1) {
                gUiScreen->actionRow++;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((menu->repeat & 1) && (s32)gUiScreen->actionRow > 0) {
                gUiScreen->actionRow--;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        gItemChoice[0] = gUiScreen->actionRow;
        ran = 0;
        /* Confirm: refuse an empty cell (except swap and store); David's combine moves the item instead; else run the
           action and go to its step. */
        if (menu->pressed & CTRL_CONFIRM) {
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
            /* By the action chosen. */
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
                /* Action 5: show the item's model for 120 frames (4 seconds). */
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
                /* Action 9: run the bag's action on the row and close. */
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
        /* Cancel: back to the item cells, the box closes. */
        if (menu->pressed & CTRL_MENU_CANCEL) {
            clear_item_message();
            gUiScreen->unk3046 = 0;
            if (gMenu.listKind == 14) {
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
        /* COMBINE: the cursor picks the item to combine with; confirm combines, cancel goes back. */
        if (move_bounded_byte_cursor(menu, &gUiScreen->slot, gUiScreen->itemCursor[gUiScreen->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(gUiScreen->slot, &gUiScreen->slot, gUiScreen->sel, 0, 1);
        if (c->character == CHARACTER_CINDY) {
            gItemCellB[0] = &gUiScreen->storage[BAG_ROW(gUiScreen->slot)];
        } else {
            gItemCellB[0] = &gUiScreen->items[gUiScreen->sel][gUiScreen->slot];
        }
        if (menu->pressed & CTRL_MENU_CANCEL) {
            gUiScreen->step = BOXSTEP_ACTION;
            gItemMessageShown[0] = 0;
            request_bank_zero_sound_event_one();
            break;
        }
        if (cell->present != 0 && (menu->pressed & CTRL_CONFIRM)) {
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
        /* HAND_OVER: show the help text until the character's hand-over action ends, then close. */
        if (c->act[0] != 1 || c->act[1] == 0x25) {
            gUiScreen->step = BOXSTEP_ACTION;
            gUiScreen->unk3044 = 0;
            gUiScreen->step = BOXSTEP_START;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(14));
        break;
    case BOXSTEP_USE:
        /* USE: show the help text until the use action is done, then close. */
        if (run_item_action_handler(3, c, &c->extraItems[gUiScreen->unk306B])) {
            gUiScreen->step = BOXSTEP_ACTION;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(15));
        break;
    case BOXSTEP_MESSAGE:
        /* MESSAGE: a message shows until cancel. */
        if (menu->pressed & CTRL_MENU_CANCEL) {
            gUiScreen->step = BOXSTEP_ACTION;
            request_bank_zero_sound_event_one();
        }
        break;
    case BOXSTEP_CONFIRM:
        /* CONFIRM: a yes/no question; confirm acts on the answer, cancel goes back. */
        if (gUiScreen->unk303F == 11) {
            if ((menu->repeat & 1) && gUiScreen->questionCursor == 1) {
                gUiScreen->questionCursor = 0;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((menu->repeat & 2) && gUiScreen->questionCursor == 0) {
                gUiScreen->questionCursor = 1;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        if (menu->pressed & CTRL_CONFIRM) {
            if (gUiScreen->unk303F == 11) {
                gItemCursor.unk5 = 0;
                gItemCursor.target = gUiScreen->questionCursor;
                run_item_action_handler(2, c, &c->extraItems[gUiScreen->unk3071 + 1]);
            } else {
                run_item_action_handler(2, c, &c->items[gItemCursor.item]);
            }
            request_bank_zero_sound_event_zero();
            gUiScreen->unk3048 = 1;
            if (gUiScreen->questionCursor == 0) {
                gUiScreen->step++;
            }
            gItemCursor.depth = 1;
        } else if (menu->pressed & CTRL_MENU_CANCEL) {
            request_bank_zero_sound_event_one();
            gUiScreen->step++;
            gItemCursor.depth = 1;
        }
        break;
    case BOXSTEP_AGAIN:
        /* AGAIN: back to the list. */
        gItemPopupOpen[0] = 1;
        gUiScreen->step = BOXSTEP_ACTION;
        break;
    case BOXSTEP_SWAP:
        /* SWAP: the cursor picks the item to swap with. */
        end_item_selection();
        move_item_cursor(menu, gUiScreen->itemCursor[gUiScreen->sel], &menu->boxItem);
        place_inventory_cursor(menu->boxItem, &menu->boxItem, gUiScreen->sel, 0, 0);
        gItemCellA[0] = &gUiScreen->items[gUiScreen->sel][menu->boxItem];
        gItemCellB[0] = &gUiScreen->storage[menu->boxRow + 1];
        if (menu->pressed & CTRL_CONFIRM) {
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
        if (menu->pressed & CTRL_MENU_CANCEL) {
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
        /* STORE: the cursor picks the item to put into Alyssa's bag (the green, blue and red herbs, items 300 to 302,
           are handled apart). */
        end_item_selection();
        move_item_cursor(menu, gUiScreen->itemCursor[gUiScreen->sel], &menu->boxItem);
        place_inventory_cursor(menu->boxItem, &menu->boxItem, gUiScreen->sel, 0, 0);
        if (menu->pressed & CTRL_CONFIRM) {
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
        if (menu->pressed & CTRL_MENU_CANCEL) {
            BACK_TO_ROWS(menu);
            request_bank_zero_sound_event_one();
        }
        break;
    case BOXSTEP_MOVE:
        /* MOVE: the cursor picks where to move the item (David). */
        end_item_selection();
        gBoxPickEnded[0] = 0;
        if (move_bounded_byte_cursor(menu, &gUiScreen->slot, gUiScreen->itemCursor[gUiScreen->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(gUiScreen->slot, &gUiScreen->slot, gUiScreen->sel, 0, 1);
        gItemCellA[0] = &gUiScreen->items[gUiScreen->sel][gUiScreen->slot];
        gItemCellB[0] = &gUiScreen->storage[menu->boxRow + 1];
        if (menu->pressed & CTRL_CONFIRM) {
            gItemCursor.target = gUiScreen->slot;
            run_item_action_handler(4, c, &c->extraItems[menu->boxRow + 1]);
            gItemMessageShown[0] = 0;
            gBoxTargetRow[0] = 0;
            gItemCellB[0] = NULL;
            gItemCellA[0] = &gUiScreen->storage[0];
            goto done;
        }
        if (menu->pressed & CTRL_MENU_CANCEL) {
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
/* The box closes. */
close:
    gItemMessageShown[0] = 0;
    clear_item_message();
    gUiScreen->unk1 = 0;
    gUiScreen->unk3046 = 0;
    return 0;
}

/* The parts of the item page (gMenu.part). */
enum {
    PART_START,
    PART_ITEMS,         /* the carried items */
    PART_BAG            /* what a character has besides */
};

/* The steps of a part (gMenu.partStep). */
enum {
    PARTSTEP_CURSOR,
    PARTSTEP_ITEM,      /* an item's actions are open */
    PARTSTEP_ROWS,      /* the bag: the cursor is on its cells; the items: one is picked up */
    PARTSTEP_ROW_ITEM   /* the actions of a cell of the bag are open */
};

/* Makes the cell of the shown player's carried item the cursor is on the chosen one.
   Both games. */
#define CHOOSE_CARRIED() gItemCellA[0] = &gUiScreen->items[gUiScreen->sel][gItemRequestRow[0]]

/* Shows the model of the chosen item, if there is one.
   Both games. */
#define SHOW_CHOSEN_MODEL()        \
    cell = gItemCellA[0];          \
    if (cell != NULL) {            \
        gItemModelShown[0] = 1;    \
    } else {                       \
        gItemModelShown[0] = 0;    \
    }

/* Goes to the page before or after when one of the shoulder buttons asks for it; leaves the function.
   Both games. */
#define CHANGE_PAGE()                            \
    if (menu->pressed & CTRL_MENU_NEXT_PAGE) {   \
        menu->changePage = 1;                    \
        return;                                  \
    }                                            \
    if (menu->pressed & CTRL_MENU_PREV_PAGE) {   \
        menu->changePage = 2;                    \
        return;                                  \
    }

/* Opens the list of actions of the chosen item.
   Both games. */
#define OPEN_ACTIONS(who, kind, next)   \
    gItemListKind[0] = kind;       \
    gItemCursor.action = 0;        \
    gItemCursor.depth = 1;         \
    ItemMenu_LoadActions(who);      \
    clear_item_message();          \
    gUiScreen->step = 0;           \
    gItemPopupKind[0] = kind;      \
    gItemChoice[0] = 0;            \
    gItemPopupOpen[0] = 1;         \
    menu->partStep = next

/* Puts the cursor on the cells of the bag.
   Both games. */
#define PLACE_ON_ROWS()                                                     \
    place_inventory_cursor(menu->boxRow, &menu->boxRow, gUiScreen->sel, 2, 0); \
    gItemCellA[0] = &gUiScreen->storage[gItemRequestRow[0] + 1];            \
    start_item_selection()

/* Puts the item screen back on your own player, unless the player chosen now is still one of the four listed (the
   others in the room). The same as the twin in item_icon_packets.c.
   Name: worked out from what it does.
   Runs on the item screen each frame it runs (ItemMenu_Run), so the screen never stays on a player who has left the
   room.
   Games: Both games.
   Versions: Japanese. */
static void reset_selected_player_if_unlisted(void) {
    u8 sel;
    s32 i;
    u8 *owner;
    UiScreen *p;

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    sel = gGamePlayerNo[0];    /* SLES_515.89 reads these the other way round */
    p = gUiScreen;
#else

    p = gUiScreen;
    sel = gGamePlayerNo[0];
#endif
    if (p->sel != sel) {
        owner = &p->sel;
        for (i = 0; i < 4; i++) {
            if (p->players[i] == *owner) {
                return;
            }
        }
        *owner = sel;
    }
}

/* Says whether an item is a wide one, drawn across two cells side by side: the top bit (0x80) of a cell's first byte
   (present). Out: not 0 for a wide item, 0 for an ordinary one.
   Name: worked out from what it does.
   The item screen asks when it moves the cursor over the items (ItemMenu_Run).
   Games: Both games.
   Versions: Japanese. */
static inline s32 takes_two_cells(u8 present) {
    return present & 0x80;
}

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
/* the menu's itemModelShown, by its own label (gItemModelShown on the Japanese disc) */
extern u8 gItemModelShownFlag[];
#endif

/* Runs the item page of the in-game menu for one frame: the cursor over the carried items and over the bag, and the box
   of actions of the item chosen (ItemMenu_RunBox).
     Step map (gMenu.part, then gMenu.partStep): START picks where the cursor starts; ITEMS: CURSOR moves over the
     carried items, ITEM has the box open, ROWS has an item picked up; BAG: CURSOR moves over the bag, ITEM has the box
     open, ROWS moves over the bag's cells, ROW_ITEM has a cell's box open.
   Name: worked out from what it does.

   match: the count goes up before the cell is found, and most ends of a step leave the function at once, as the
   original.

   Games: Both games.
   Versions: Japanese. */
void ItemMenu_Run(void) {
    s32 last;
    Menu *menu;
    s32 before;
    DrawObjFull *owner;
    InvCell *cell;
    ItemInfo *info;
    s32 i;
    s32 content;
    s32 flags;
    s32 shown;
    DrawObjFull *c;
    s32 next;
    s32 kind;
    s32 list;
    s32 present;
    s32 id;
    s32 n;

    menu = &gMenu;
    switch (gMenu.part) {
    case PART_START:
        /* START: clear the page's state and put the cursor on the carried items (picking one up at once when the
           character's motion kind is 9). */
        memset(gItemSelection, 0, 0x5C);
        memset(gUiScreen, 0, MENU_AT(0x3138));
        gUiScreen->sel = gGamePlayerNo[0];
        gUiScreen->itemCursor[0] = 4;
        gUiScreen->itemCursor[1] = 4;
        gUiScreen->itemCursor[2] = 4;
        gUiScreen->itemCursor[3] = 4;
        c = &gPlayers[gUiScreen->sel];
        gItemCursor.item = 0;
        menu->itemRow = 0;
        if (c->motionKind == 9) {
            menu->part = PART_ITEMS;
            menu->partStep = PARTSTEP_ROWS;
            D_0048C014[0] = 0;
            D_0048C015[0] = 0;
            D_00723F96[0] = 0;
            D_00723F97[0] = 0;
            cell = &gUiScreen->offeredCell;
            cell->present = 0;
            cell->content = c->pickUpItem;
            info = ItemSlot_GetInfo(cell->content);
            cell->flags = info->flags;
            cell->unk4F = info->unkC;
            fill_item_cell_text(&gRoomItems[cell->content], cell);
            for (i = 0; i < gUiScreen->itemCursor[gUiScreen->sel]; i++) {
                if (c->items[i] == 0) {
                    break;
                }
            }
            if (i == gUiScreen->itemCursor[gUiScreen->sel]) {
                gItemCursor.item = 0;
            } else {
                gItemCursor.item = i;
            }
            menu->itemRow = gItemCursor.item;
        } else {
            menu->part = PART_ITEMS;
            menu->partStep = PARTSTEP_CURSOR;
        }
        gItemSelection[0] = 1;
        for (i = 0; i < 4; i++) {
            gUiScreen->players[i] = 0xFF;
        }
        end_item_selection();
        return;
    case PART_ITEMS:
        /* ITEMS: the carried items. */
        gItemPagePart[0] = 0;
        register_menu_draw();
        shown = gUiScreen->sel;
        reset_selected_player_if_unlisted();
        if (gUiScreen->sel != shown) {
            reset_item_screen_state();
            return;
        }
        c = &gPlayers[gUiScreen->sel];
        gBoxPickEnded[0] = 1;
        ItemMenu_FillCells(gUiScreen->sel);
        if (menu->partStep != PARTSTEP_ROWS) {
            CHOOSE_CARRIED();
        } else {
            gUiScreen->offeredCell.present = 1;
        }
        switch (menu->partStep) {
        case PARTSTEP_CURSOR:
            /* The cursor moves over the items; confirm opens the box; across the edge goes to the bag. */
            if (menu->pressed & (CTRL_MENU_CLOSE | CTRL_MENU_CANCEL)) {
                close_status_menu();
                return;
            }
            CHANGE_PAGE();
            before = gItemCursor.item;
            move_item_cursor(menu, gUiScreen->itemCursor[gUiScreen->sel], &gItemCursor.item);
            if ((menu->pressed & CTRL_MENU_DOWN) && before == gItemCursor.item && gUiScreen->sel == gGamePlayerNo[0]) {
                menu->part = PART_BAG;
                menu->partStep = PARTSTEP_CURSOR;
                menu->boxRow = 0;
                gUiScreen->unk306E = 0;
                request_bank_zero_sound_event_two();
                return;
            }
            if ((menu->pressed & (CTRL_MENU_LEFT | CTRL_MENU_RIGHT)) && before == gItemCursor.item) {
                next = find_next_listed_player(menu->pressed);
                if (next != -1 && next != gUiScreen->sel) {
                    gUiScreen->sel = next;
                    reset_item_screen_state();
                    return;
                }
            }
            place_inventory_cursor(gItemCursor.item, &menu->itemRow, gUiScreen->sel, 0, 0);
            CHOOSE_CARRIED();
            SHOW_CHOSEN_MODEL();
            if (menu->pressed & CTRL_CONFIRM) {
                if (gUiScreen->sel != gGamePlayerNo[0]) {
                    if (gItemCellA[0]->present != 0) {
                        if (get_session_mode_byte() == 0) {
                            gItemListKind[0] = 0x11;
                        } else {
                            gItemListKind[0] = 0xF;
                        }
                        gItemCursor.action = 0;
                        gItemCursor.depth = 1;
                        clear_item_message();
                        gUiScreen->step = 0;
                        gItemChoice[0] = 0;
                        gItemPopupOpen[0] = 1;
                        gItemPopupKind[0] = gCellListKind[0] = gItemListKind[0];
                        menu->partStep = PARTSTEP_ITEM;
                        if (gPlayerItemsHidden[gUiScreen->sel] == 1) {
                            gItemCursor.unk5 = 0;
                            gItemPopupKind[0] = gCellListKind[0] = gItemListKind[0] = 0x10;
                        }
                        request_bank_zero_sound_event_four();
                        return;
                    } else {
                        request_bank_zero_sound_event_three();
                        return;
                    }
                } else {
                    if ((kind = ItemMenu_GetCellListKind(menu->itemRow, NULL)) != 0) {
                        OPEN_ACTIONS(c, kind, PARTSTEP_ITEM);
                        request_bank_zero_sound_event_four();
                        return;
                    } else {
                        request_bank_zero_sound_event_three();
                        return;
                    }
                }
            } else if ((menu->pressed & 0x100) && gUiScreen->sel == gGamePlayerNo[0]) {
                if ((kind = ItemMenu_GetCellListKind(menu->itemRow, NULL)) != 0) {
                    if (ItemMenu_RowHasValue(kind, 6) && Char_ItemActionBlocked(c, 6) == 0) {
                        c->useItem = gItemCellA[0]->id;
                        c->act[0] = 1;
                        c->act[1] = 0x24;
                        c->act[2] = 0;
                        c->act[3] = 0;
                        Char_SaveStart(c);
                        Char_SendUpdate(c, 1);
                        close_status_menu();
#ifndef VERSION_F2
                        if (gOptions.buttonType != 1)
#endif
                        {
                            D_0048C020[0] &= ~0x100;
                        }
                        return;
                    } else {
                        request_bank_zero_sound_event_three();
                    }
                }
            }
            return;
        case PARTSTEP_ITEM:
            /* The box is open on an item: run it; when it closes, back to the cursor. */
            CHOOSE_CARRIED();
            SHOW_CHOSEN_MODEL();
            present = cell->present;
            content = cell->content;
            id = cell->id;
            if (ItemMenu_RunScreen(cell) == 0) {
                menu->partStep = PARTSTEP_CURSOR;
                gItemPopupOpen[0] = 0;
            } else if ((gItemCellA[0]->present != 0 || gItemListKind[0] != 0x10) &&
                       selected_cell_differs(present, id, content)) {
                gItemMessageShown[0] = 0;
                clear_item_message();
                gUiScreen->unk1 = 0;
                gUiScreen->unk3046 = 0;
                menu->partStep = PARTSTEP_CURSOR;
                gItemPopupOpen[0] = 0;
            }
            break;
        case PARTSTEP_ROWS:
            /* An item is picked up: move it, or put it down. */
            if (D_0048C014[0] < 2) {
                last = gItemCursor.item;
                if (last != 4) {
                    move_item_cursor(menu, gUiScreen->itemCursor[gUiScreen->sel], &gItemCursor.item);
                    if ((menu->pressed & CTRL_MENU_DOWN) && c->character >= CHARACTER_YOKO && gItemCursor.item >= 2 &&
                        last == gItemCursor.item) {
                        gItemCursor.item = 4;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else if (menu->pressed & CTRL_MENU_UP) {
                    gItemCursor.item = last - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                place_inventory_cursor(gItemCursor.item, &menu->itemRow, gUiScreen->sel, 0, 0);
                if (gItemCursor.item < 4) {
                    CHOOSE_CARRIED();
                    SHOW_CHOSEN_MODEL();
                }
                if (gItemCursor.item == 4) {
#ifdef VERSION_F2
                    menu->canCombine = 0;
                    if (D_0048C014[0] != menu->canCombine) {
                        D_0048C014[0] = menu->canCombine;
                    }
#endif
                    gUiScreen->canTake = 1;
                    gItemCellA[0] = &gUiScreen->storage[gItemCursor.item - 4];
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
                    /* The US and PAL discs show the turning model only while the offered cell holds an item. */
                    if (gUiScreen->offeredCell.present == 1) {
                        gItemModelShownFlag[0] = 1;
                        return;
                    }
                    gItemModelShownFlag[0] = 0;
#endif
                    return;
                } else if (gItemCursor.item < 4) {
                    cell = gItemCellA[0];
                    for (i = 0, n = 0; i < gUiScreen->itemCursor[gUiScreen->sel]; cell++, i++) {
                        flags = cell->present;
                        if (flags != 0) {
                            if (takes_two_cells(flags)) {
                                n += 2;
                            } else {
                                n++;
                            }
                        }
                    }
                    n++;
                    cell = &gUiScreen->items[gUiScreen->sel][gItemCursor.item];
                    flags = cell->present;
                    if (flags != 0) {
                        n--;
                    }
                    if (takes_two_cells(flags)) {
                        n--;
                    }
                    if (n > gUiScreen->itemCursor[gUiScreen->sel]) {
                        gUiScreen->canTake = 0;
                    } else {
                        gUiScreen->canTake = 1;
                    }
                    menu->canCombine = 0;
                    if (Item_GetCombineKind(cell->itemId, c->pickUpItem) == 4) {
                        menu->canCombine = 1;
                    }
                    if (D_0048C014[0] != menu->canCombine) {
                        D_0048C014[0] = menu->canCombine;
                        return;
                    }
                } else {
                    menu->canCombine = 0;
                    if (D_0048C014[0] != menu->canCombine) {
                        D_0048C014[0] = menu->canCombine;
                        return;
                    }
                }
            } else if (gUiScreen->canTake != 0 && D_00723F96[0] != 0) {
                if ((menu->pressed & CTRL_MENU_LEFT) && menu->answer == 0) {
                    menu->answer = 1;
                    play_bank_sound_default(11, 0);
                } else if ((menu->pressed & CTRL_MENU_RIGHT) && menu->answer == 1) {
                    menu->answer = 0;
                    play_bank_sound_default(11, 0);
                }
                D_0048C015[0] = menu->answer;
            }
            return;
        }
        break;
    case PART_BAG:
        /* BAG: the character's extra items. */
        gItemModelShown[0] = 0;
        gBoxPickEnded[0] = 1;
        ItemMenu_FillCells(gUiScreen->sel);
        owner = &gPlayers[gUiScreen->sel];
        switch (menu->partStep) {
        case PARTSTEP_CURSOR:
            CHANGE_PAGE();
            gItemPagePart[0] = 1;
            place_inventory_cursor(menu->boxRow, &menu->boxRow, gUiScreen->sel, 1, 0);
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the US and PAL discs read the row once */
            gItemCellA[0] = &gUiScreen->storage[i = gItemRequestRow[0]];
            gUiScreen->unk306B = i;
#else
            gItemCellA[0] = &gUiScreen->storage[gItemRequestRow[0]];
            gUiScreen->unk306B = gItemRequestRow[0];
#endif
            if (menu->pressed & (CTRL_MENU_CLOSE | CTRL_MENU_CANCEL)) {
                close_status_menu();
                return;
            }
            if (menu->pressed & CTRL_CONFIRM) {
                if ((list = ItemMenu_GetCellListKind(menu->boxRow, (u8 *)1)) != 0) {
                    if (owner->character >= CHARACTER_DAVID) {
                        menu->partStep = PARTSTEP_ROWS;
                        menu->boxRow = 0;
                        PLACE_ON_ROWS();
                        gBagRowCount[0] = count_row_entries_in_use(owner->character);
                    } else {
                        OPEN_ACTIONS(owner, list, PARTSTEP_ITEM);
                    }
                    request_bank_zero_sound_event_four();
                } else if (gUiScreen->storage[0].present != 0 && owner->character >= CHARACTER_DAVID) {
                    gUiScreen->unk306E = 1;
                    menu->partStep = PARTSTEP_ROWS;
                    menu->boxRow = 0;
                    PLACE_ON_ROWS();
                    gBagRowCount[0] = count_row_entries_in_use(owner->character);
                    request_bank_zero_sound_event_four();
                } else {
                    request_bank_zero_sound_event_three();
                }
                return;
            } else if (menu->pressed & CTRL_MENU_UP) {
                menu->part = PART_ITEMS;
                menu->partStep = PARTSTEP_CURSOR;
                request_bank_zero_sound_event_two();
                return;
            } else {
                empty_context_callback(owner, menu->pressed, menu->repeat);
            }
            return;
        case PARTSTEP_ITEM:
            gItemPagePart[0] = 1;
            if (ItemMenu_RunBox(gItemCellA[0]) == 0) {
                menu->partStep = PARTSTEP_CURSOR;
                gItemPopupOpen[0] = 0;
            }
            break;
        case PARTSTEP_ROWS:
            /* The cursor is on the bag's cells (Yoko's and Cindy's bags have rows). */
            CHANGE_PAGE();
            gItemPagePart[0] = 2;
            gBagRowCount[0] = gBagSizes[owner->character];
            move_item_cursor(menu, gBagRowCount[0], &menu->boxRow);
            place_inventory_cursor(menu->boxRow, &menu->boxRow, gUiScreen->sel, 2, 0);
            gUiScreen->unk306B = gItemRequestRow[0] + 1;
            if (owner->character == CHARACTER_CINDY) {
                gItemCellA[0] = &gUiScreen->storage[gItemSelection[0xC] * 9 + 1];
            } else {
                gItemCellA[0] = &gUiScreen->storage[gItemSelection[0xC] + 1];
            }
            gItemModelShown[0] = 0;
            if (owner->character >= CHARACTER_YOKO && gItemCellA[0] != NULL) {
                gItemModelShown[0] = 1;
            }
            if (menu->pressed & CTRL_MENU_CANCEL) {
                menu->partStep = PARTSTEP_CURSOR;
                menu->boxRow = 0;
                gItemModelShown[0] = 0;
                end_item_selection();
                gUiScreen->unk306E = 0;
                request_bank_zero_sound_event_one();
                return;
            } else if (menu->pressed & CTRL_CONFIRM) {
                switch (owner->character) {
                case CHARACTER_YOKO:
                    list = 10;
                    break;
                case CHARACTER_CINDY:
                    if (gItemCellA[0]->present != 0) {
                        list = 11;
                    } else {
                        list = 0;
                        request_bank_zero_sound_event_three();
                    }
                    break;
                default:
                    list = ItemMenu_GetCellListKind(menu->boxRow + 1, (u8 *)1);
                    break;
                }
                if (list != 0) {
                    gItemListKind[0] = list;
                    gItemCursor.action = 0;
                    gItemCursor.depth = 1;
                    ItemMenu_LoadActions(owner);
                    clear_item_message();
                    gUiScreen->step = 0;
                    gItemPopupOpen[0] = 1;
                    gItemPopupKind[0] = list;
                    gItemChoice[0] = 0;
                    menu->partStep = PARTSTEP_ROW_ITEM;
                    request_bank_zero_sound_event_four();
                }
            }
            return;
        case PARTSTEP_ROW_ITEM:
            /* A cell's box is open: run it; when it closes, back to the cells. */
            gItemModelShown[0] = 0;
            if (owner->character >= CHARACTER_YOKO && gItemCellA[0] != NULL) {
                gItemModelShown[0] = 1;
            }
            gItemPagePart[0] = 2;
            cell = gItemCellA[0];
            present = cell->present;
            content = cell->content;
            id = cell->id;
            if (ItemMenu_RunBox(cell) == 0) {
                menu->partStep = PARTSTEP_ROWS;
                gItemPopupOpen[0] = 0;
            } else if (gItemListKind[0] != 10 && gItemListKind[0] != 14 &&
                       selected_cell_differs(present, id, content)) {
                menu->partStep = PARTSTEP_ROWS;
                PLACE_ON_ROWS();
                gItemCellB[0] = NULL;
                gItemMessageShown[0] = 0;
                clear_item_message();
                gUiScreen->unk1 = 0;
                gUiScreen->unk3046 = 0;
                gItemPopupOpen[0] = 0;
            }
            break;
        }
        break;
    }
}
