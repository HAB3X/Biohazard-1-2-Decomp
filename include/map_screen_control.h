/* BOTH GAMES | include > map_screen_control.h */
#ifndef MAP_SCREEN_CONTROL_H
#define MAP_SCREEN_CONTROL_H

#include "common.h"
#include "map_view.h"
#include "object.h"
#include "inventory_ui_screen.h"

extern MapView *gMapDefinition;
extern DrawObjFull gPlayers[8];

void close_status_menu(void);
void register_menu_draw(void);
void center_map_view_on_player(MapView *view);
s32 find_npc_floor(Npc *n);
s32 find_next_map_view(void);
void play_bank_sound_default(s32 id, s32 bank);
#ifdef VERSION_F2
s32 is_jim_in_underbelly_room_4(void);
s32 MapView_DiffersFromCurrent(s32 id);
#endif

#endif
