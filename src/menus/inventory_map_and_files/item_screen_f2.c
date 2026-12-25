/* FILE 2 ONLY | menus > inventory map and files > item_screen_f2.c */
/* Small pieces of the item and file screens (File 2): the text of a file's title and description, the name of an
   item, the file list's pad control (update_file_pages_menu), the item action buttons, the yes and no question and two
   drafts (the cursor place and the tab strip). The item screen's per-frame control is in item_screen_control.c and
   its drawing in inventory_drawing_f2.c. */

#include "common.h"
#include "ctrl_bits.h"
#include "inventory_screens_f2.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "effect.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "files_background.h"
#include "item_msg_bg.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "menus_collection_decls.h"
#include "menus_collection_f2_decls.h"

extern char D_0070DDB0[];
extern u8 D_00720BE1[];             /* the answer picked: 0 the first */
extern char D_00766CF0[];
extern char D_00766DE0[];
void set_active_font_palette_index(s32 clut);
char *get_message_table_entry_text(s32 id);
char *get_message_string_second(s32 id);
char **func_1C1DA0(void);
void func_1B5090(const char *text);



extern ItemMsgWork *gFilesBackground;
extern ItemMsgPiece D_006FFAA4;
extern ItemMsgPiece D_006FFAC8;
extern s16 D_0023B208[];
extern u8 D_00723F9E;
void write_background_scroll_uv(FilesBackground *work, s64 *slot);




/* The highlight record seen as pairs of halfwords, the way the popup copies it. */
typedef struct UiRectRaw {
    UiPoint pt[3];
} UiRectRaw;
extern u8 D_007671F2[];
extern u8 D_00767210[];
extern u8 D_00767211[];
extern u8 *D_0073F330[];
extern UiPoint D_0073FB60[];
extern UiRect D_0073FB80;
extern UiRect D_0073FB8C;

extern u8 D_00720BA4[];
void draw_ui_sprites(UiRect *rect, s32 n, u32 color);
char *get_inventory_menu_label(s32 n);
s32 measure_text_width(char *s);

s32 close_menu_if_not_usable(void);
s32 count_found_files(void);
void FoundFile_OpenF2(s32 n);


extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern s8 D_00723FA2[];
extern u8 *D_24B230;
u8 *find_room_message_block(u8 id);
void decode_ff_xor_message_string(u8 *src, s8 *dst);

/* Makes the actor visible. Identical to set_actor_visible_b; no C code calls either: they sit in a table of the game's
   functions (game_ptr_tables_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_actor_visible_a(ActorF2 *a) {
    a->visible = 1;
}

/* Makes the actor visible. Identical to set_actor_visible_a.
   Name: worked out from what it does.
   The game calls it from a table of functions (game_ptr_tables_f2.c), as its twin above.
   Games: File 2 only.
   Versions: Japanese. */
void set_actor_visible_b(ActorF2 *a) {
    a->visible = 1;
}


#ifdef NON_MATCHING   /* draw_screen_tab_strip: 75 instructions against 66; the work pointer sits in one register */

/* Draws the strip of three tab pieces across the top of the item message window, then the piece of the current tab
   (D_00723F9E) with its background scrolling.
   Name: worked out from what it does.
   Runs each frame the menu's background is queued (queue_menu_background); you see the tabs along the top.
   Games: File 2 only.
   Versions: Japanese. */
void draw_screen_tab_strip(void) {
    ItemMsgWork *work = gFilesBackground;
    ItemMsgPiece piece;
    s32 i;

    piece = D_006FFAA4;
    for (i = 0; i < 3; i++) {
        piece.x = D_0023B208[i] + 7;
        piece.y = 0x1C;
        append_background_sprite((FileBgSprite *)&piece);
    }
    piece = D_006FFAC8;
    piece.data = work->table;
    piece.x = D_0023B208[D_00723F9E] + 7;
    piece.y = 0x1C;
    append_background_sprite((FileBgSprite *)&piece);
    write_background_scroll_uv((FilesBackground *)work, work->table[work->selected]);
}
#endif


/* Copies a special item's name (the first text of its message table entry) into a text line, or an empty one when
   there is none, and returns the line.
   Name: worked out from what it does.
   Runs each frame the special item list page draws a name (draw_special_item_list_page).
   Games: File 2 only.
   Versions: Japanese. */
char *copy_file_title_text(s32 id) {
    const char *text = get_message_table_entry_text(id);

    if (text == NULL) {
        D_00766DE0[0] = 0;
    } else {
        strcpy(D_00766DE0, text);
    }
    return D_00766DE0;
}

/* Copies a special item's description (the second text of its message table entry) into a text line, or an empty one
   when there is none, and returns the line.
   Name: worked out from what it does.
   Runs when the special item list page shows the chosen item (draw_special_item_list_page).
   Games: File 2 only.
   Versions: Japanese. */
char *copy_file_description_text(s32 id) {
    const char *text = get_message_string_second(id);

    if (text == NULL) {
        D_00766CF0[0] = 0;
    } else {
        strcpy(D_00766CF0, text);
    }
    return D_00766CF0;
}

/* Returns the readable name of an item in a shared buffer (an empty string when it has none). Items numbered 10000
   and up belong to the room and take their name from the scenario's text record; the others are found by number range
   in the common item text. File 1's twin has the same name.
   Name: worked out from what it does.
   Runs when an item notice or the "Obtained" line is built (show_local_player_obtained_item_text).
   Games: File 2 only.
   Versions: Japanese. */
s8 *get_item_name_text(s32 itemId) {
    s32 itemNo = itemId & 0xFFFF;
    s8 *name = D_00723FA2;
    u8 *srcText = NULL;
    u8 *sceneRec;
    u8 *table;
    u8 *entry;
    s32 row;
    s32 itemKey;
    u32 first;
    u32 rangeBase;

    D_00723FA2[0] = 0;
    /* An item of the room (10000 and up): look its name up in the scenario's text record. */
    if (itemNo >= 0x2710) {
        sceneRec = find_room_message_block((u8)gOptions.scenario);
        if (sceneRec != NULL) {
            itemKey = (u16)itemId - D_00723EC4[0];
            entry = sceneRec + 4;
            for (row = 0; row < 32; row++, entry += 4) {
                if (itemKey == entry[3]) {
                    break;
                }
            }
            if (row <= sceneRec[3]) {
                srcText = sceneRec + (row << 6) + 0x84;
            }
        }
    } else {
        /* Any other item: find its number's range in the common item text, then the item in that range. */
        table = D_24B230;
        if (table != NULL) {
            for (row = 0; row < 9; row++) {
                if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                    break;
                }
            }
            if (row >= 9) {
                row = 8;
            }
            rangeBase = D_006FE4E0[row].base;
            first = D_006FE508[row];
            row = D_006FE509[row];
            entry = table + 4;
            itemKey = itemNo - rangeBase;
            entry += first * 4;
            while ((s32)first <= (s32)row) {
                if (itemKey == entry[3]) {
                    break;
                }
                first++;
                entry += 4;
            }
            if ((s32)first <= row) {
                srcText = table + (first << 6) + 0x204;
            }
        }
    }
    /* Decode the name (it is stored scrambled) into the shared buffer. */
    if (srcText == NULL) {
        return name;
    }
    decode_ff_xor_message_string(srcText, name);
    return D_00723FA2;
}
#ifdef NON_MATCHING   /* place_inventory_cursor: 259 against 266; slot flag pointer and coordinates stay in registers */
/* One 0x98-byte item cell of the item screen's work block (at 0x20); bit 7 of its first byte marks a full-width
   item. */
typedef struct InventoryCell {
    u8 flags; /* 0x00 */
    u8 pad01[0x98 - 0x1];
} InventoryCell;

/* A slot of the actor table (0x1100 bytes each). */
typedef struct ItemScreenActorSlot {
    u8 pad000[0x1E2];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x1100 - 0x1E4];
} ItemScreenActorSlot;

/* Where the item cursor sits for the two slots being chosen (File 2 layout), named by offset. */
typedef struct CursorPlacement {
    u8 pad00[0xC];
    s8 unkC; /* 0x0C */
    s8 unkD; /* 0x0D */
    s16 unkE; /* 0x0E */
    s16 unk10; /* 0x10 */
    s8 unk12; /* 0x12 */
    s8 unk13; /* 0x13 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    u8 pad18[0x23 - 0x18];
    s8 unk23; /* 0x23 */
} CursorPlacement;

extern CursorPlacement D_00720B80;
extern s16 D_00740A90[];
extern s16 D_00740A92[];
extern ItemScreenActorSlot gPlayers[];
extern u32 gCharacterCount;

/* Works out where the item cursor of a player's slot sits on the item screen: the cell for the player's place among
   the other players in the room, then the cells laid two to a row (a full-width item takes a whole row). Stores the
   cell and the entry number (count: the entry under the cursor, as File 1's twin calls it) in the cursor record
   chosen by `which`, and writes the same number back through `out`.
   Name: worked out from what it does.
   Runs when the item screen puts its cursor on a list (ItemMenu_Run, ItemMenu_RunBox, run_room_item_take_request).
   Games: File 2 only.
   Versions: Japanese. */
void place_inventory_cursor(u8 count, u8 *out, s32 who, s32 mode, s32 which) {
    InventoryCell *slots = (InventoryCell *)gUiScreen->items;
    InventoryCell *slot;
    s16 rank = 0;
    s16 x;
    s16 y;
    s16 startX;
    s32 column;
    s32 i;
    u32 player;

    /* Another player: count the players before them in this room, for their column. */
    if (who != gGame.playerNo) {
        for (player = 0; player < gCharacterCount; player++) {
            if (player == gGame.playerNo) {
                continue;
            }
            if (test_any_room_owner_by_session_mode(player) == 1 && gOptions.room == gPlayers[player].unk1E2) {
                rank++;
            }
            if (player == who) {
                break;
            }
        }
    }
    /* Mode 0: the player's items, two to a row (52 dots a cell); with four or more, the cursor's row. */
    if (mode == 0) {
        s32 col = 0;

        slot = &slots[who * 12];
        startX = D_00740A90[rank * 2] - 2;
        y = D_00740A92[rank * 2] + 0x30;
        x = startX;
        if ((count & 0xFF) >= 4) {
            x = (s16)(D_00740A90[0] - 2) + 0x34;
            y = (s16)(D_00740A92[0] + 0x30) + (s16)((gUiScreen->itemCursor[who] >> 1) * 0x34 + 4);
        } else {
            for (i = 0; i < (count & 0xFF); i++) {
                column = col & 1;
                if (slot->flags & 0x80) {
                    x = startX;
                    y += 0x34;
                    col += 2;
                } else {
                    if (column == 0) {
                        x += 0x34;
                    } else {
                        x = startX;
                        y += 0x34;
                    }
                    col += 1;
                }
                slot++;
            }
        }
    } else if (mode == 1) {
        /* Mode 1: slot 49, on the cursor's row. */
        slot = &slots[49];
        x = (s16)(D_00740A90[0] - 2) + 0x34;
        y = (s16)(D_00740A92[0] + 0x30) + (s16)((gUiScreen->itemCursor[who] >> 1) * 0x34 + 4);
    } else {
        /* Any other mode: the items at slot 50 on, laid out the same way. */
        s32 col = 0;

        slot = &slots[50];
        startX = D_00740A90[0] - 2;
        x = startX;
        y = D_00740A92[0] + 0x30;
        for (i = 0; i < (count & 0xFF); i++) {
            column = col & 1;
            if (slot->flags & 0x80) {
                x = startX;
                y += 0x34;
                col += 2;
            } else {
                if (column == 0) {
                    x += 0x34;
                } else {
                    x = startX;
                    y += 0x34;
                }
                col += 1;
            }
            slot++;
        }
    }
    if (which == 0) {
        D_00720B80.unkC = count;
        D_00720B80.unkD = (slot->flags & 0x80) ? 1 : 0;
        D_00720B80.unkE = x;
        D_00720B80.unk10 = y;
    } else {
        D_00720B80.unk12 = count;
        D_00720B80.unk13 = (slot->flags & 0x80) ? 1 : 0;
        D_00720B80.unk14 = x;
        D_00720B80.unk16 = y;
        D_00720B80.unk23 = 1;
    }
    *out = count;
}
#endif

/* match: built with one compiler setting off (copy propagation), as the original. */
#pragma push
#pragma opt_propagation off
/* update_file_pages_menu: the file list and the file reader, one frame at a time.

   What the player sees. The third page of the in-game menu: the list of files (the documents found in the scenario).
   Six rows fit on screen; up and down move the highlight and scroll the list. Confirm opens the highlighted file to
   read; left and right then turn its pages, and cancel goes back to the list.

   When the game runs it. Once every frame while this page of the menu is open.

   The steps (MenuListStep, kept in gMenu.step):
     0 SET_UP   count the files found, highlight the first row          -> 1
     1 WAIT     nothing to show until a file is found; cancel closes    -> 2
     2 BROWSE   move the highlight, scroll, change page, open or close  -> 3
     3 SHOWN    a file is open: turn its pages; cancel goes back        -> 2

   This is File 2's version of File 1's update_file_reader_page (file_reader_page_f1.c). It does the same; it also
   sets unk3077 at step 0 and opens the file with File 2's own function. The special item list
   (update_special_item_list_page) is the same kind of page over the special items, without page turning.

   Nothing comes out: the function changes the menu's memory and plays the menu sounds.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void update_file_pages_menu(void) {
    u8 *row;
    s16 *scroll;
    u32 repeated;
    s16 *scroll2;
    UiScreen *list2;
    u8 *row2;
    UiScreen *list;
    Menu *menu = &gMenu;

    /* The menu shuts by itself when the character whose items are shown can no longer use it. Then there is nothing
       to do. */
    if (close_menu_if_not_usable() != 1) {
        /* While waiting or browsing, the two page buttons ask for the menu's next or previous page. */
        if (menu->step == MENULIST_STEP_WAIT || menu->step == MENULIST_STEP_BROWSE) {
            if (menu->pressed & CTRL_MENU_NEXT_PAGE) {
                menu->changePage = MENU_PAGE_NEXT;
                return;
            }
            if (menu->pressed & CTRL_MENU_PREV_PAGE) {
                menu->changePage = MENU_PAGE_PREVIOUS;
                return;
            }
        }
        switch (menu->step) {
        default:
            return;
        case MENULIST_STEP_SET_UP:
            /* Step 0: the highlight goes to the first row of an unscrolled list, and the files found are counted.
               D_00720BA4 is a mark all three list pages set here; what reads it is not known. Nor is the use of
               unk3074 and unk3075. unk3077 is set to 0xFF, "none"; the notice for a newly found file reads it. */
            D_00720BA4[0] = 1;
            gUiScreen->unk3074 = 0;
            gUiScreen->unk3075 = 0;
            gUiScreen->row = 0;
            gUiScreen->unk3077 = 0xFF;
            gUiScreen->entryCount = (u8)count_found_files();
            gUiScreen->scroll = 0;
            menu->step++;
            return;
        case MENULIST_STEP_WAIT:
            /* Step 1: with a file to show, go on to browsing. With none, the close button and cancel shut the
               menu. */
            if (gUiScreen->entryCount != 0) {
                menu->step++;
                break;
            }
            if (menu->pressed & (CTRL_MENU_CLOSE | CTRL_MENU_CANCEL)) {
                close_status_menu();
            }
            break;
        case MENULIST_STEP_BROWSE:
            /* Step 2: the player is looking through the list. repeated holds the directions pressed this frame, and
               again every so often while one is held down. */
            repeated = menu->repeat;
            if (repeated & CTRL_MENU_UP) {
                /* Up: move the highlight up a row; on the top row, scroll the list up by one instead. Each plays
                   the cursor sound. */
                list = gUiScreen;
                row = &list->row;
                if (list->row != 0) {
                    *row = list->row - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                scroll = &list->scroll;
                if (list->scroll != 0) {
                    *scroll = list->scroll - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
            }
            if (repeated & CTRL_MENU_DOWN) {
                /* Down: above the bottom row the highlight moves down, unless it is already on the last file. On
                   the bottom row the list scrolls down, unless its last file is showing. */
                list2 = gUiScreen;
                row2 = &list2->row;
                if (list2->row != MENULIST_LAST_ROW) {
                    if (list2->row != list2->entryCount - 1) {
                        *row2 = list2->row + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scroll2 = &list2->scroll;
                    if (list2->scroll + MENULIST_LAST_ROW != list2->entryCount - 1) {
                        *scroll2 = list2->scroll + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                }
            }
            /* The close button or cancel shuts the menu. */
            if (menu->pressed & (CTRL_MENU_CLOSE | CTRL_MENU_CANCEL)) {
                close_status_menu();
                return;
            }
            /* Confirm opens the highlighted file at its first page (step 3), with the confirm sound. The file's
               place in the whole list is its row on screen plus the rows scrolled past. */
            if (menu->pressed & CTRL_CONFIRM) {
                gUiScreen->page = 0;
                menu->step++;
                FoundFile_OpenF2(gUiScreen->row + gUiScreen->scroll);
                request_bank_zero_sound_event_zero();
                return;
            }
            break;
        case MENULIST_STEP_SHOWN:
            /* Step 3: a file is open. The close button shuts the menu; cancel goes back to the list (step 2) with
               the "back" sound. */
            if (menu->pressed & CTRL_MENU_CLOSE) {
                close_status_menu();
                return;
            }
            if (menu->pressed & CTRL_MENU_CANCEL) {
                menu->step--;
                request_bank_zero_sound_event_one();
                return;
            }
            /* Right turns to the next page, unless this is the last one. Sound 10 is the page turn. */
            if (menu->repeat & CTRL_MENU_RIGHT) {
                if (gUiScreen->page != gUiScreen->pageCount - 1) {
                    gUiScreen->page++;
                    play_bank_sound_default(10, 0);
                    return;
                }
            }
            /* Left turns back a page, unless this is the first one. */
            if (menu->repeat & CTRL_MENU_LEFT) {
                if (gUiScreen->page != 0) {
                    gUiScreen->page--;
                    play_bank_sound_default(10, 0);
                }
            }
            break;
        }
    }
}
#pragma pop

/* Draws the item screen's action buttons: a box for each action of the item (a list ended by 0xFF), a highlight on the
   chosen one and the action's label centred in the box.
   Name: worked out from what it does.
   Runs each frame the item screen draws (draw_inventory_screen).
   Games: File 2 only.
   Versions: Japanese. */
void draw_item_action_buttons(void) {
    s16 x;
    UiRect box;
    UiRect highlight;
    s32 i;
    u8 *action;
    char *name;
    s16 *rowX;
    s16 *rowY;
    s16 *highlightX;
    s32 offset;
    s16 y;
    s16 *highlightY;

    if (D_00767210[0] == 0) {
        return;
    }
    action = D_0073F330[D_00767211[0]];
    if (action == NULL) {
        return;
    }
    if (gUiScreen->step < 5) {
        set_font_square_size(0x10);
        set_active_font_packed_rgba(0x80808080);
        box = D_0073FB80;
        i = 0;
        /* match: the highlight's record is copied in three pairs of 2-byte numbers, as the original. */
        *(UiRectRaw *)&highlight = *(UiRectRaw *)&D_0073FB8C;
        rowX = &box.x;
        rowY = &box.y;
        highlightX = &highlight.x;
        highlightY = &highlight.y;
        for (; *action != 0xFF; action++, i++) {
            x = D_0073FB60[i].x;
            y = D_0073FB60[i].y;
            *rowX = x;
            *rowY = y;
            draw_ui_sprites(&box, 1, -1);
            if (D_007671F2[0] == i) {
                *highlightX = x;
                *highlightY = y;
                draw_ui_sprites(&highlight, 1, -1);
            }
            set_active_font_cursor_xy(x + 0x12, y + 4);
            if (D_00767211[0] == 9 && *action == 4) {
                name = get_inventory_menu_label(0xB);
            } else {
                name = get_inventory_menu_label(*action - 1);
            }
            offset = measure_text_width(name);
            offset = (0x70 - offset * 8) / 2;
            set_active_font_cursor_xy(x + offset, y + 4);
            draw_text_at_cursor(name);
        }
    }
}

/* Draws a two-line question with Yes and No, the picked answer in red. The item screen asks its yes/no questions
   with it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_yes_no_question(void) {
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x96, 0xB8);
    func_1B5090(func_1C1DA0()[0]);
    set_active_font_cursor_xy(0x96, 0xCC);
    func_1B5090(func_1C1DA0()[1]);
    if (D_00720BE1[0] == 0) {
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(D_0070DDB0);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
    } else {
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        func_1B5090(D_0070DDB0);
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
    }
}
