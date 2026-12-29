/* BOTH GAMES | include > player_start_action_steps_decls.h */
#ifndef PLAYER_START_ACTION_STEPS_DECLS_H
#define PLAYER_START_ACTION_STEPS_DECLS_H

#include "common.h"
#include "character.h"
#include "motion.h"

extern u8 *D_00360104[];
s32 actor_gauge_threshold(DrawObjFull *o, f32 percent);
s32 Char_TakeMotionChange(DrawObjFull *o);
extern DrawObjFull *gNpcList;
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_StepScriptedMotion(DrawObjFull *o);
void Actor_StartMotionOnAllTracks(DrawObjFull *o, MotionSet *set, s32 motion, f32 start,
f32 blend);
void Effect_NewBleedingEffect(DrawObjFull *player);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void InteractionJob_FinishForPlayer(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Door_EmptySlotStartHook(Character *o, u8 model);
s32 Player_GetHealthLevel(s32 i);
void Grid_AddAllCollision(void);
#ifdef VERSION_F2
u16 MotionSet_FindMotion();
#endif
#ifdef VERSION_F2
void InteractionJob_FinishForPlayerF2(DrawObjFull *o); /* File 2's InteractionJob_FinishForPlayer */
#endif
#ifdef VERSION_F2
u8 Char_FindSideOfRoomModel(DrawObjFull *o, s16 angle); /* File 2's side probe, with a fifth answer */
#endif
#ifdef VERSION_F2
void func_00566DA0(void);
void Items_RunTimers(void);
extern s8 D_0048C02A[]; /* not 0 while a message is played (gGame.unkCA in File 1) */
#endif

s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
#endif
