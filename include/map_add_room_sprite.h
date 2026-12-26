/* BOTH GAMES | include > map_add_room_sprite.h */
#ifndef MAP_ADD_ROOM_SPRITE_H
#define MAP_ADD_ROOM_SPRITE_H

#include "common.h"
#include "map_state.h"

extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */
extern s32 D_00281DBC[];    /* the screen's width */
extern s32 D_00281DC0[];    /* and height */

u8 *Map_AddRoomSprite(MapState *map, u8 *p);

#endif
