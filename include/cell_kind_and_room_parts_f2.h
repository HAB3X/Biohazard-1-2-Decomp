/* FILE 2 ONLY | include > cell_kind_and_room_parts_f2.h */
#ifndef CELL_KIND_AND_ROOM_PARTS_F2_H
#define CELL_KIND_AND_ROOM_PARTS_F2_H

#include "common.h"
#include "item.h"
#include "options.h"
#include "effect.h"
#include "inventory_ui_screen.h"
#include "map_state.h"

extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern UiScreen *gUiScreen;
extern s8 gCellListKind[];
extern MapState gMapScreen;
extern s32 gImagePacketBase[];
extern s32 gMapFile[];

s32 get_session_mode_byte(void);
ItemInfo *ItemSlot_GetInfo(u8 i);
s32 Scenario_HasNoMap();

s32 ItemMenu_GetCellListKind(s32 idx, s32 storage);
void list_room_map_parts(s32 room, s32 *parts);

#endif
