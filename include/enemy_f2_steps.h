/* BOTH GAMES | include > enemy_f2_steps.h */
#ifndef ENEMY_F2_STEPS_H
#define ENEMY_F2_STEPS_H

/* What the File 2 enemy step files share: the zombie's go-to-target and grab steps (enemies/zombie/
   zombie_go_to_target_f2.c, zombie_grab_steps_f2.c) and the common state steps
   (enemies/common/enemy_action_steps_f2.c). */

#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "thing.h"

/* Data, by address. */
extern f32 D_007267C8[];    /* the offset from the route point that the zombie walks to */
extern Vec3 D_00726A48;     /* where the zombie stands beside a grabbed player (turned by the zombie's heading) */
extern Vec3 D_00726A80;     /* the same for the holding step */
extern s32 D_00720940[];    /* the shadow definitions of the variants (see ShadowDef in hit_shapes.h) */
extern void (*D_007201D0[])(ActorF2 *a);    /* the handlers of Enemy_RunAction, by step */
extern ActorF2 *gEnemyList;     /* the enemies in the room, linked by next */
extern EnemySet gEnemySets[];   /* the scenario's enemy sets */
extern u8 gEnemySetTimer[];     /* per enemy set: its wait timer (0xFF: off) */

/* The animation and routing of an actor. */
s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);   /* the callers hold the enemy as an ActorF2 and cast */
void Enemy_EndAction(ActorF2 *a);
s32 Enemy_TurnYawLimited(Actor *a, s16 turn, s16 step);
void move_actor_by_rotated_offset(Actor *a, f32 range, f32 *target, f32 *offset);
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void Enemy_StartAction1ByOnline(ActorF2 *a);
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);
f32 Enemy_GetScale(ActorF2 *a);
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
s32 probe_rotated_offset_against_grid(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit,
                                                                  Vec3 *normal);
s32 Npc_MayInteractWith(ActorF2 *a, void *p, u32 range, s32 n, f32 far);

/* match: no prototype, the callers pass two to four of its arguments. */
s32 Enemy_SendChangedMessage();

#endif
