/* FILE 2 ONLY | include > mark_room_seen_f2.h */
#ifndef MARK_ROOM_SEEN_F2_H
#define MARK_ROOM_SEEN_F2_H

#include "common.h"
#include "menus_inventory_map_and_files_types.h"

void reload_map_if_loaded(void);
void list_room_map_parts(s32, s32 *);

void mark_room_seen(s32 room);

#endif
