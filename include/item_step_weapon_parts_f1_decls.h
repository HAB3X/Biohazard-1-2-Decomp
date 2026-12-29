/* FILE 1 ONLY | include > item_step_weapon_parts_f1_decls.h */
#ifndef ITEM_STEP_WEAPON_PARTS_F1_DECLS_H
#define ITEM_STEP_WEAPON_PARTS_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern DrawObjFull gPlayers[];
extern RoomObjModel D_0039A3D0;
void ItemActor_Update(ItemObj *o);
f32 interpolate_key_pairs_and_mark_end(u8 *data, s16 frame, s32 n, s32 *end);
#endif
