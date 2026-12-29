/* FILE 1 ONLY | include > game_rooms_objects_f1_decls.h */
#ifndef GAME_ROOMS_OBJECTS_F1_DECLS_H
#define GAME_ROOMS_OBJECTS_F1_DECLS_H

#include "common.h"
#include "actor.h"
#include "roomslot.h"

s8 Grid_GetFewestPushers(u8 type);

PlaceCells *Grid_ResolveRotatedCells(RoomExtraSlot *g);
extern u16 D_00395E68[];
void Grid_AddAllCollision(void);
s32 Grid_ClassifyPush(s32 id, Actor *t);

#endif
