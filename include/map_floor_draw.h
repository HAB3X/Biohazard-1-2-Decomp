/* BOTH GAMES | include > map_floor_draw.h */
#ifndef MAP_FLOOR_DRAW_H
#define MAP_FLOOR_DRAW_H

#include "common.h"
#include "map_state.h"
#include "map_view.h"
#include "menus_inventory_map_and_files_types.h"

/* The opened map. */
extern MapView *gMapDefinition;
extern MapState gMapScreen;
extern PositionRecord gPositionRecords[];
extern DrawObjFull gPlayers[8];
#ifdef VERSION_F2
/* The room map file (File 1: gOptions.mapBuf). */
extern s32 gMapFile[];
#endif
s32 test_room_seen(s32 unused, s32 room);
u8 *append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate(MapState *map, u8 *p);
s32 strlen(const s8 *s);
s8 *strchr(const s8 *s, s32 c);

/* What is at an offset in the map file.
   Both games. */
#ifdef VERSION_F2
#define MAP_FILE_AT(at) ((at) + gMapFile[0])
#else
#define MAP_FILE_AT(at) ((at) + (s32)gOptions.mapBuf)
#endif

#endif
