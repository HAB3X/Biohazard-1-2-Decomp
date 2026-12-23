/* BOTH GAMES | include > game_not_sorted_yet_f2_decls.h */
#ifndef GAME_NOT_SORTED_YET_F2_DECLS_H
#define GAME_NOT_SORTED_YET_F2_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "actord.h"
#include "effect.h"
#include "game_not_sorted_yet_types.h"
#include "job.h"
#include "room_model_keys.h"

void Effect_SpawnScaled(s32 id, void *m, f32 *ofs, s32 life, f32 scale);
s32 Player_IsBusyOrFlagged(void);
void Job_SendOwnKind4ToStep5F2(void *a);

extern u8 D_0071A05A[]; /* unk2A of the enemy sets (0x60 bytes each) */
void func_005AAB90(void *task);
void update_pose_following_effect();
extern u8 D_0071F5CB[];
extern f32 D_007518E0[][4];
extern s32 D_007518EC[][4];
extern u8 D_00751960[][2];
extern f32 D_00751970[][4];          /* func_00590010's stand places: position, heading */
extern s32 D_0075197C[][4];
void Effect_UpdateThenFadeOut();
extern u8 D_0071F59F[];
void func_0068C650(f32 *pos, f32 *ref, f32 *out);
void route_matching_actor_event_record(DrawObjFull *a);
void Char_EndSlot7Job(Thing *a);
void func_005B7A30(Thing *t);
void func_005B7B10(Thing *t);
void func_005B7C80(Thing *t);
void Crow_AttackSpinFall(Thing *t);
void Crow_AttackTurnAway(Thing *t);
extern s8 D_006D8030[][3];
void Crow_StartStepTimersF2(Thing *t);
u8 TentacleTip_PickNearestPlayer(Thing *t);
extern f32 D_24925C;
void Effect_Spawn41AtBone(Actor *a, s32 x, f32 v);
extern s32 D_0023A7F4[];
s32 Enemy_IsRoomOwnedHere(void);
u8 func_006B3580(ActorF2 *a);
extern f32 D_0074E948[];
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
s16 Enemy_RandomWaitFrames();
extern u8 D_0074FEE0[];
extern u8 D_0074FEEC[];
extern u32 D_00718200[];
void Char_RunKindStep(DrawObjFull *o);
s32 func_0054A860(f32 r, ContactRec *rec, f32 *prev, f32 *cur);
extern u8 D_007173A0[];
void Enemy_ForgetTargets();
void spawn_linked_effects_72_73_74(DrawObjFull *o);
extern u8 D_0071F5A2[];
void func_005B2C80(f32 *pos, s16 life, s32 a, s32 b, f32 scale);
extern u8 D_0071F5C1[];
extern u8 D_0071F602[];
extern u8 D_0071F581[];
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);
extern MoveKey *D_0024A5F0; /* the fixed lift keys */
void Crow_MoveByMotionStepF2(Thing *t);
void request_random_actor_sound_variant(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_00718EE0[][8];
extern u8 D_00718F50[][8];
extern u8 D_00718FD0[][8];
extern u8 D_00718FB0[][8]; /* Actor_StepHitThenDie's File 2 motions */
extern u8 D_00719020[][8];
extern u8 D_007190C0[][8];
s32 f2_func_00687AD0(ActorF2 *a);
void Enemy_SwitchAction(ActorF2 *a, u8 act, u8 step);
extern Vec3 D_0074E9C8;
void TentacleTip_SetStepTimers(Thing *t);
extern s32 D_0071A350[];
void Effect_UpdateSimple(Obj250L *e);
void Npc_StepWay(DrawObjFull *o);
void Char_SettleAfterMove(DrawObjFull *o);
extern void *D_0074ECF0[];
extern void *D_00750ED0[];
extern void *D_0074FDC0[];
extern void *D_00750440[];
extern void *D_24A628[];
extern void *D_0076AE20[];
void func_00548D70(Thing *t, u8 state);
u8 TentacleTip_PickTarget(Thing *t);
extern Obj250L *D_0024AF94;
void func_00551560(Thing *t);
void func_005511F0(Thing *t);
extern Job D_00387890[];
void Job_End(Job *j, DrawObjFull *o);
void func_0059D490(void *o, u8 model);
extern f32 D_00239D5C;
extern f32 D_00476E08[];
void Shot_Create();
void TentacleTip_ChooseAction(Thing *t);
void Char_TurnToward(DrawObjFull *o, s32 mode);

#endif
