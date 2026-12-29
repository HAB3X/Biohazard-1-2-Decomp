/* FILE 2 ONLY | include > grid_areas_and_push_f2.h */
#ifndef GRID_AREAS_AND_PUSH_F2_H
#define GRID_AREAS_AND_PUSH_F2_H

#include "common.h"
#include "trigger_zones_decls.h"
#include "room_objects.h"




extern s32 gCharacterCount;

void Grid_GetFootprintCorners();
void Grid_GetSideAreaQuads();
void Grid_BuildFootprintQuad();
s32 Zone_Free();
Aot *create_active_type81_proxy();
Aot *create_active_type82_proxy();
Aot *create_active_type83_proxy();
s32 is_session_submode_1_or_2(void);

void Grid_RefreshAreas(RoomExtraSlot *s);
s8 Grid_MayPushFromSide(u8 n, u16 yaw, u8 who);

#endif
