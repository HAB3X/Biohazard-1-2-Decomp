/* FILE 2 ONLY | include > menu_draw_item_page_text_f2.h */
#ifndef MENU_DRAW_ITEM_PAGE_TEXT_F2_H
#define MENU_DRAW_ITEM_PAGE_TEXT_F2_H

#include "common.h"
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

typedef InvCell InvEntry;

extern u8 D_00491354[];
extern InvCell *gItemCellA[];
extern InvCell *gItemCellB[];
extern u8 D_00723F96[];
extern u8 D_00723F97[];
extern s32 D_00723EE0[];
extern u8 D_00720BE1[];
extern u8 D_00720BE2[];
extern u8 gItemCursor[];
extern u8 gItemMessageShown[];
extern u8 gItemPopupKind[];
extern char D_0070DD60[];
extern char D_0070DD70[];
extern char D_0070DD80[];
extern char D_0070DD88[];
extern char D_0070DD90[];
extern char D_0070DDA0[];
extern char D_0070DDA8[];
extern char D_0070DDB0[];
extern char D_0070DDB8[];

char *get_inventory_action_help_text_unchecked(s32 n);
char *get_plain_yes_no_label_unchecked(s32 n);
s32 is_item_page_ready(void);
s32 item_shows_count(u32 flags, s32 id);
s32 is_countable_item(s32 id);
s32 test_same_content_inventory_pair();

void Menu_DrawItemPageText(void);

#endif
