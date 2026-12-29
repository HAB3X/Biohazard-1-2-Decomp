/* FILE 1 ONLY | include > leechman_room_route_f1_decls.h */
#ifndef LEECHMAN_ROOM_ROUTE_F1_DECLS_H
#define LEECHMAN_ROOM_ROUTE_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "enemy_set_route_work.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    s16 unk12;
    u8 pad14[2];
    s16 unk16;
    u8 unk18;
} RouteSubWork;

extern s8 D_0048BF88[];
extern u32 gEventFlags[];
extern u8 gEnemySetTimer[];
s8 *EnemySet_FindRouteList(EnemySet *rec);
s8 Route_FindRoom(s8 room, s8 *list);
void Route_RoomsEitherSide(EnemySet *o, s8 *ring, s8 at, s8 *out);
s8 EnemySet_Respawns(EnemySet *e);
s8 EnemySet_CanPassNode(s8 node);
s8 Route_PickPointNearby(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void EnemySet_MoveAndTell(EnemySet *rec, f32 *pos);
u8 RouteNode_PointByte(EnemySetRouteWork *w, s8 node);
void write_record39_and_optionally_send(EnemySet *rec, u8 val);
s8 EnemySet_WaitThenSendIntoRoom(EnemySet *rec, void *w, s8 next);
s32 EnemySet_WaitAtDoor(EnemySet *rec, void *w, s8 next);
void EnemySet_PlaceInRoom(EnemySet *rec, u8 *o, s32 a);
s8 EnemySet_DeadRespawnsNoTimer(EnemySet *e);
void start_enemy_set_route(EnemySet *rec, void *w);
void EnemySet_StartRouteWork(EnemySet *rec, void *w, s16 a, u8 b, s8 *nodes, u8 idx);
#endif
