/* BOTH GAMES | include > item_screen_control.h */
#ifndef ITEM_SCREEN_CONTROL_H
#define ITEM_SCREEN_CONTROL_H

#include "common.h"
#include "object.h"
#include "inventory_ui_screen.h"
#include "menus_inventory_map_and_files_types.h"

/* Where the item screen's cursors are. */
typedef struct {
    u8 item;            /* 0x00: the item */
    u8 action;          /* 0x01: what is done with it */
    u8 target;          /* 0x02: the other item */
    u8 unk3;
    u8 depth;           /* 0x04: how many lists are open: 0 closed, 1 the items, 2 an action's own */
    u8 unk5;            /* 0x05 */
    u8 unk6[2];
    u8 kinds[8];        /* 0x08: of each action in the list, what kind it is */
} ItemCursor;

extern ItemCursor gItemCursor;

extern u8 gItemChoice[];
extern u8 gItemMessageShown[];
extern u8 gItemModelShown[];
extern InvCell *gItemCellB[];
extern UiScreen gMenu;
extern DrawObjFull gPlayers[8];

s32 run_item_confirm_screen_a(UiScreen *scr, Choice *c);
s32 run_item_confirm_screen_b(UiScreen *scr, Choice *c);
s32 run_room_item_take_request(UiScreen *scr, Choice *c);
void ItemMenu_MoveCursor(DrawObjFull *c, s32 which);
u8 ItemMenu_RunSelected(DrawObjFull *c);
void move_item_cursor(UiScreen *input, s32 count, u8 *cursor);
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit);
void place_inventory_cursor(u8 entry, u8 *outEntry, s32 player, s32 which, s32 second);
u8 run_item_action_handler(s32 i, DrawObjFull *o, u8 *a);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
void Char_TidyItems(DrawObjFull *o);
void mark_own_items_changed(DrawObjFull *o);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void clear_item_message(void);
char *get_inventory_action_help_text_unchecked(s32 id);
void set_font_square_size(s32 n);
void set_active_font_palette_index(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);

#endif
