/* FILE 2 ONLY | include > player_34_f2_decls.h */
#ifndef PLAYER_34_F2_DECLS_H
#define PLAYER_34_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"

extern EnemySet gEnemySets[];
void Enemy_ChangeShape(ActorF2 *o, u8 shape);
void Player_RoomStartOwn();
void Char_PlaceInNewRoom();
s32 Enemy18_ClingToWall();
extern ActorF2 *gEnemyList;
void Zombie_SetMotionBlend();
/* match: no prototype, the callers pass two or three of its arguments. */
void Char_SendUpdate();
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
s32 get_first_room_owner(s32 room);
extern u8 gPlayers[];
s32 f2_func_00687AD0(ActorF2 *a);
extern ActorF2 *gEnemy41Target;
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Enemy_NoticeBrainTargetA(ActorF2 *a, s32 x, f32 y);
s32 Enemy41_PickCloseAttack(ActorF2 *a);
void Enemy41_PickSpottedAction(ActorF2 *a);
extern SpeedRow gEnemySpeedsColumn1[];
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);
typedef struct {
    s32 (*fn[3])(ActorF2 *a, ActorF2 *held);
} HeldTable;
typedef struct {
    void (*fn[3])(ActorF2 *a);
} CallTable1;
extern HeldTable D_00720258;
extern CallTable1 D_00720238;

extern f32 gDoorTimings[];

void Char_StepWalk(DrawObjFull *o);

void actor_action_one_states_09_0a_0b(DrawObjFull *o);

extern u8 gRoomCamerasCurrent[];
#endif
