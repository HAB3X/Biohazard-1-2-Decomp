/* BOTH GAMES | include > game_player_f2_decls.h */
#ifndef GAME_PLAYER_F2_DECLS_H
#define GAME_PLAYER_F2_DECLS_H

#include "common.h"
#include "actord.h"
#include "enemy.h"
#include "npc.h"
#include "actor_f2.h"

extern u32 D_0048FFF8[];
extern u32 D_0048FFFC[];
void Actor_SetAction();
void Enemy_ForgetTargets();
extern f32 D_249198;
extern u8 gFrameStep;
void Enemy_EnterActionStep();
s16 Enemy_RollWaitFrames(u8 row);
extern u16 D_003065B2[];
extern u8 D_00750000[][5];
extern u8 D_007501F0[][5];
extern s16 D_24B2D0;
extern s16 D_24B2F8;
extern s16 D_0071A0A4[][3];
void *Actor_FindByNumber(u8 id);
extern Vec3 D_00718728;
extern Vec3 D_00718738;
extern u8 D_00717C58[];
extern u8 D_00717958[];
extern u8 D_00717968[];
extern u8 D_00717998[];
extern u8 D_007179A8[];
extern u8 D_0071A052[];
extern u8 D_00760669[];
extern s8 D_007530B0[][16];
extern Vec3 D_0071C3B0[];
extern s16 D_249AC8[4];
void func_0065CA90(s32 frame, void *t, f32 scale, f32 speed);
extern f32 D_00726F9C[][17]; /* per attack: [0] the chance of double damage */
void Enemy_SetFullColour();
void Enemy_PickNextAction();
extern s16 D_0071A0D4[];
extern u8 D_24A590[8];
extern u8 D_24A5C8[8];
s8 EnemySet_NextRouteRoom(EnemySet *set);
s8 func_005DA960(u8 a, u8 b);
s32 func_00631D60(ActorD *a, u8 item);
void func_00631EE0(ActorD *a, u8 item);
extern f32 D_0071C4A0[];
s16 S16_ClampAbs(s16 v, s16 limit);
void func_005D95D0(ActorD *a);
s32 func_0063A470(ActorD *a, ActorD *e, f32 *p, s32 x);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
extern u8 gRoomGrid[];
extern s8 D_004912C8[];
extern f32 D_00728430[];
extern u8 D_007530B1[][16];
extern s8 D_00753180[];
extern s8 D_00753181[];
extern s16 D_24B164;
extern u8 D_396E1C[][0x40];
void func_0057B590(ActorD *a, s32 x, s32 y, s32 z);
void Scissortail_ChooseTargetActionF2(ActorD *a);
void TimedText_ShowMode0(s32 text, s32 frames);
void Npc_Reset(Npc *n);
void func_007036D0(void *n);
void func_00703710(Npc *n);
void func_007036F0(Npc *n);
void func_00703700(Npc *n);
void func_00703720(Npc *n);
extern u16 D_00728F40[][4];
extern u8 D_0071E018[];
extern Vec3 D_00726A48;
extern u8 D_007200A0[];
extern f32 D_007201F8[];
void *Enemy_FindAttacker();
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
extern s32 D_00720940[];
void Enemy_UpdateChaseGoal();
s32 Effect_Free();
void Effect_ReleaseParts();
extern f32 gEnemySpeedsColumn2[][3];
void *func_0063E290(ActorD *a);
void Char_SwapWadingWalkF2(void *a);
extern void *D_24B2EC;
extern s16 D_0071A140[];
extern s16 D_0071A146[];
extern Vec3 D_0074FD70[];
s16 *func_005521C0(s32 a, f32 *m, Vec3 *pos, s32 id);
void func_007039B0(void *t);
extern f32 D_24918C;
extern s32 D_24AFC8;
void Effect_UpdateThenFadeOut();
s32 func_00633B30(ActorD *a);
s16 Enemy_RandomWaitFrames(void);
extern s8 D_0074ECE0[][3];
s32 func_006F2740(void *room, void *mark, u8 a, s32 b);
extern f32 kGpTwoPi;
void Actor_BuildRotationFromTurns();
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
extern s16 D_00249E28[];
void func_00710D60(s32 frame, void *t, s32 a, s32 idx, f32 speed);
extern s32 D_0072094C[];
void func_0054D2E0(void);
/* match: no prototype, the callers pass two to four of its arguments. */
extern s8 D_24B2CC;
extern s8 D_24B2F4;
extern f32 D_00720200[];
s32 func_00708D00();
extern u8 *gScenarioSoundBanks[];
void func_00600A70(Npc *n);
extern u8 D_0071A069[][0x60];
extern f32 D_2491B0;
extern f32 D_00750850[];
void Vec3_Set(f32 *p, f32 x, f32 y, f32 z);
extern u8 D_00726F98[][0x44];
void Actor_PlayKindSound();
void Char_ResetForRoomChange(ActorF2 *a);

#endif
