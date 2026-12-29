/* BOTH GAMES | include > thanatos_leap_into_room_decls.h */
#ifndef THANATOS_LEAP_INTO_ROOM_DECLS_H
#define THANATOS_LEAP_INTO_ROOM_DECLS_H

#include "ver.h"
#include "common.h"
#include "thing.h"
#include "game_enemies_thanatos_types.h"
#include "effect.h"



typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[ENM_VER(0xD58, 0xD74) - VER(0xD8, 0xD8)];
    f32 vel[3];             /* 0xD58 (File 2: 0xD74) */
} ThanatosLeapView;

typedef struct {
    s32 v;
    u8 pad[0x5C];
} SetRowW;

extern u8 gFrameStep;
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
extern u32 D_0048ADA0[];
extern f32 D_00707B70[];
extern f32 D_00707B74[];
extern f32 D_00707B78[];
extern f32 D_00707B7C[];
void Enemy_SendScenarioMessageOnce(Thing *t, s32 a);
void Actor_ClearTrackRestartMarks(Actor *o);
void EvFlag_PutAsOurs(s32 flag, s32 v);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
Obj250L *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs, s32 counter);
void Enemy_ForgetTargets(Thing *t);
void Thanatos_ChooseNext(Thing *t);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
extern void (*D_00709210[])(Thing *t);
#endif
