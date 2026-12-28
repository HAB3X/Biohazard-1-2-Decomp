/* FILE 1 ONLY | include > menu_load_player_items_f1.h */
#ifndef MENU_LOAD_PLAYER_ITEMS_F1_H
#define MENU_LOAD_PLAYER_ITEMS_F1_H

/* What filling the item page of a player uses in File 1. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "item.h"
#include "uiscreen.h"
#include "world_state.h"

extern DrawObjFull gPlayers[];
extern u8 D_00477984[];             /* each player's NPC model, one DrawObjFull apart */
extern u8 gPlayerItemsHidden[];

s32 find_npc_model_name_index(s32 id);
char *get_alternate_character_name(s32 idx);
char *strcpy(char *dst, const char *src);
void *memset(void *s, int c, u32 n);
void fill_item_cell_text();
ItemInfo *ItemSlot_GetInfo(u8 slot);
void load_storage_cells();

void Menu_LoadPlayerItems(UiScreen *scr, s32 player, s32 reset);

#endif
