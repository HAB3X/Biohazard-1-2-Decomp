/* FILE 1 ONLY | include > menu_draw_item_page_text_f1_decls.h */
#ifndef MENU_DRAW_ITEM_PAGE_TEXT_F1_DECLS_H
#define MENU_DRAW_ITEM_PAGE_TEXT_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "menus_inventory_map_and_files_types.h"

typedef struct {
    u8 used;            /* 0x00 */
    u8 pad1;
    u16 id;             /* 0x02 */
    u8 pad4[0x48 - 4];
    u32 flags;          /* 0x48 */
} InvEntry;           /* the same as in files_and_map_3.c */


extern InvCell *gItemCellA[];
extern char D_0070DD60[];      /* a cell's name as its number */
extern char D_0070DD70[];      /* the same, for a scenario's own item */
extern char D_0070DD80[];      /* and as its words */
extern char D_0070DD88[];
extern char D_0070DD90[];
extern char D_0070DDA0[];
extern u8 gItemMessageShown[];
extern InvCell *gItemCellB[];
extern char D_0070DDA8[];
extern u8 gItemPopupKind[];
extern u8 D_00723F96[];
extern u8 D_0048C014[];
extern u8 D_00723F97[];
extern char D_0070DDB0[];
extern char D_0070DDB8[];
extern u8 D_00720BE1[];
extern u8 D_00720BE2[];
extern s32 D_00723EE0[];
void set_font_square_size(s32 size);
s32 is_item_page_ready(void);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_packed_rgba(u32 rgba);
void draw_text_at_cursor(char *text);
s32 item_shows_count(u32 flags, s32 id);
s32 is_countable_item(s32 id);
char *get_inventory_action_help_text_unchecked(s32 id);
char *get_plain_yes_no_label_unchecked(s32 n);
s32 test_same_content_inventory_pair();
#endif
