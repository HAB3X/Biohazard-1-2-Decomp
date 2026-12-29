/* BOTH GAMES | include > game_rooms_objects_decls.h */
#ifndef GAME_ROOMS_OBJECTS_DECLS_H
#define GAME_ROOMS_OBJECTS_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "item.h"
#include "roomslot.h"

extern s8 gRoomObjectCount;
s8 Grid_ClaimSecondaryDirection(u8 id, u16 angle);
void Grid_ClearSecondaryClaim(u8 slot);
void Grid_DecayPush(u8 id);
void Grid_DecrementCount(u8 id);
s32 Grid_FindUnder(s8 *out, f32 *pos);
s32 Grid_GetCell(s32 *cell, const f32 *p);
s8 Grid_GetMostPushers(u8 id);
u8 Grid_GetPushSound(u8 id);
s8 Grid_GetFewestPushers(u8 id);
void Grid_IncrementCount(u8 id);
void Grid_LoadPlacementsF2(void);
void Grid_MakeAreas(RoomExtraSlot *s);
void Grid_ResetRequest(u8 id);
void Grid_SetUpRoom(void);
void Grid_UpdatePos(RoomExtraSlot *s);
void Grid_UpdatePositionRecord(u8 slot);
s32 Grid_IsLeftFree(RoomExtraSlot *r);
void RoomObjects_InitScenario(void);
void clear_room_grid_and_counters(void);
RoomExtraSlot * Grid_Alloc(s8 room, s8 unk2);
void func_00688AE0(void);
ItemObj * Grid_CreateActor(s16 id, s32 kind, s32 model);
void func_0068AA90(u8 idx, u8 bit);
void Grid_MoveCharF2(s8 enter, s8 leave, s32 who);
f32 Grid_GetTopHeight(u8 idx);
s32 Grid_IsRightFree(RoomExtraSlot *r);
s32 Grid_IsFrontFree(RoomExtraSlot *r);
s32 Grid_IsBackFree(RoomExtraSlot *r);
s32 Grid_CountStandingPlayers(RoomExtraSlot *rec, s32 slot);
void set_stand_position_beside_grid_slot(DrawObjFull *o, u8 id);
void Grid_RebuildOccupancy(void);

#endif
