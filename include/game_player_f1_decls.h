/* BOTH GAMES | include > game_player_f1_decls.h */
#ifndef GAME_PLAYER_F1_DECLS_H
#define GAME_PLAYER_F1_DECLS_H

#include "common.h"
#include "world_state.h"
#include "effect.h"
#include "npc.h"

void Model_ClearBonePartsForMotion(Thing *o, s16 motion);
s32 advance_track_and_extract_motion(DrawObjFull *o, u16 layer, f32 speed);
s8 Actor_AdvanceMainMotion(DrawObjFull *o, f32 speed);
void Model_RestoreBoneParts(Thing *o);
extern s16 gRoomItemCount[][0x1E];
extern f32 D_0023AE68[];
extern f32 D_006E6BD0[];
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
extern u8 D_00477A80[][CHARACTER_SIZE];
void build_actor_matrix_from_deltas(Thing *t);
extern u8 D_0048C02B[];
void Npc_DeadNoop(Npc *n);
void Npc_EnterCommandStep2(Npc *n);
void Npc_InitCommandStep1(Npc *n);
void Npc64_WaitForLife(Npc *n);
void Npc_StepRestorePoseCmd(Npc *n);
void Npc64_WalkToNextRoom(Npc *n);
void Npc64_ConversationTurn(Npc *n);
void send_periodic_actions_to_others(Npc *n);
struct RelocTimers;
s32 roll_relocation_timers(s32 unused, struct RelocTimers *r);
s32 func_0069C4C0(s32 a, s32 b);
void Enemy_CopyPoseAndAdvanceStep();
s32 Npc_Free(Thing *t);
void Npc_WaitForCharacterWithin300(Thing *t);
void Npc_WalkToFixedSpot(Thing *t);
extern u16 D_48C074[];
void flCalcTransSI();
u8 Item_FindPairAction(DrawObjFull *o, u8 *first, u8 *second);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void Char_StepFaceMotions(void);
extern Vec3 D_006FB840;
void Npc_WalkTo(Npc *n, f32 *pos);
extern u8 D_0023B3E8[8];
void Npc_FindWantedTarget();
extern u8 D_006E5948[];
extern u32 gGlobalFlags[];
extern void *D_0023A7A0[2]; /* per kind: the curve channels */
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

#endif
