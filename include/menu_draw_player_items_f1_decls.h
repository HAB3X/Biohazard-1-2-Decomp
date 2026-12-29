/* FILE 1 ONLY | include > menu_draw_player_items_f1_decls.h */
#ifndef MENU_DRAW_PLAYER_ITEMS_F1_DECLS_H
#define MENU_DRAW_PLAYER_ITEMS_F1_DECLS_H

#include "common.h"
#include "object.h"
#include "uiscreen.h"
#include "place_inventory_cursor.h"
#include "menus_inventory_map_and_files_types.h"

#define TARGET_SLOT_COLOR 0xFFFF0000

extern UiSprite D_006FEB60[];   /* the card */
extern s16 D_006FEB30[][2];     /* where each player's card goes */
extern u32 D_006FEB40[];        /* the card's colour, by state */
extern AtlasEntry gMenuIcons[];
extern u8 gGamePlayerNo[];
extern UiSprite D_006FEC00[];   /* the frames of a long list of slots */
extern UiSprite D_006FECE0[];   /* the lights on them */
extern u8 gPlayerItemsHidden[];
extern UiSprite D_006FEBC0[];   /* the frames of a short list */
extern UiSprite D_006FECA0[];   /* the lights on them */
extern s16 D_006FEBB0[][2];     /* where each player's slots go */
extern u8 gItemPagePart[];
extern u8 gItemMessageShown[];
extern u8 gBoxPickEnded[];
extern u8 gBoxTargetRow[];
extern UiSprite D_006FEC7C;     /* the light on the extra slot */
extern u8 gItemSelecting[];
extern UiSprite D_006FEC70;     /* the frame of the extra slot */
extern u8 gItemRequestRow[];
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);
void Menu_DrawPlayerItemGrid(s32 player, s32 panel);

void Menu_DrawPlayerItems(s32 player, s32 panel);

#endif
