/* BOTH GAMES | include > position_record_store.h */
#ifndef POSITION_RECORD_STORE_H
#define POSITION_RECORD_STORE_H

#include "common.h"
#include "menus_inventory_map_and_files_types.h"

extern PosPoolEntry gPositionRecords[];

void deactivate_first_position_record(s32 id);

void store_position_record(PosPoolEntry *rec);

#endif
