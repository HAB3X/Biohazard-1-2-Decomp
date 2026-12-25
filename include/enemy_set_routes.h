/* BOTH GAMES | include > enemy_set_routes.h */
#ifndef ENEMY_SET_ROUTES_H
#define ENEMY_SET_ROUTES_H

/* Enemy sets that walk from room to room along a route of rooms (the route functions in src/game/rooms), and the
   scenario operations that run them. Used by enemy_set_routes_f1.c and enemy_set_routes_f2.c. */

#include "common.h"
#include "enemy.h"
#include "reloc_record.h"
#include "enemy_set_route_work.h"


/* Route functions defined in the other route files (src/game/rooms/rooms_2.c to rooms_route_search.c). */
/* match: the two scenario_room_tasks files, where the original compiled advance_enemy_set_route, call the door lookup
   and the first route point with an s32 target and no sign extension; they include enemy_set_routes_wide.h, which
   defines ROUTE_TARGET_WIDE before this header. */
#ifdef ROUTE_TARGET_WIDE
#define ROUTE_TARGET_TYPE s32
#else
#define ROUTE_TARGET_TYPE s8
#endif
s8 Room_NextRoomOnRoute(s8 from, ROUTE_TARGET_TYPE to, s8 *next);
s32 Route_Word3BitSet(u16 row, u8 bit);
s32 Route_Word0BitSet(u16 row, u8 bit);
s16 EnemySet_RouteWaitValue(EnemySet *set);
s8 *EnemySet_FindRouteList(EnemySet *set);
s8 Route_FindRoom(s8 room, s8 *list);
void Route_RoomsEitherSide(u8 *set, s8 *ring, s8 at, s8 *out);
u8 *Epp_LookUpRespawnPoint(u16 a, u16 b, u16 slot);
/* Two views of one function: files that define ROUTE_TARGET_WIDE pass the target room as s32, the others as s8 (the
   original's callers differ), so the prototype is chosen at compile time and is not a duplicate. */
#ifdef ROUTE_TARGET_WIDE
s8 Route_FindNearestPoint(f32 *pos, s32 to, s8 a, s8 b);
#else
s8 Route_FindNearestPoint(f32 *pos, s8 to, s8 a, s8 b);
#endif
s8 Route_PickPointNearby(f32 *pos, ROUTE_TARGET_TYPE to, s8 a, s8 b,
                                                                          s32 c);
s8 Enemy_PickRoutePoint(f32 *pos, ROUTE_TARGET_TYPE to, s8 from);
void EnemySet_SetPoseResetAndTell(EnemySet *set, f32 *pos, s16 hp, u8 b, u8 c);
void EnemySet_StartRouteWait(EnemySet *set, EnemySetRouteWork *work);
void EnemySet_ArriveInRoomAndTell(EnemySet *set, s32 to, s32 edge, s16 r);
void EnemySet_SetByte40AndSend(EnemySet *set, u8 value);
void EnemySet_AdvanceRouteCursor(EnemySet *set, s8 *list);
void Switch_HoldCounter(u8 node, u8 edge, s32 value);
s32 Room_ChooseRecordStep(void);
s32 service_record_route_substates_waits_point_progress_and_pose_transitions(void *a, void *b);

extern s16 gEnemyTypeRouteValue[];  /* per enemy type: its value for a door on its route (60 for most types) */

/* The enemy sets' functions of this file. */
s32 run_hellfire_enemy_set_operation(s32 a, s32 b, s32 gate, s32 mode);
s32 get_enemy_type_route_value(EnemySet *set);
void start_enemy_set_route(EnemySet *set, EnemySetRouteWork *work);
s32 poll_enemy_set_door_gate(EnemySet *set, EnemySetRouteWork *work, s8 to);
s32 poll_enemy_set_two_way_door(EnemySet *set, EnemySetRouteWork *work, s8 to);
s32 advance_enemy_set_route(EnemySet *set, EnemySetRouteWork *work, ROUTE_TARGET_TYPE to, s8 *seq);

#endif
