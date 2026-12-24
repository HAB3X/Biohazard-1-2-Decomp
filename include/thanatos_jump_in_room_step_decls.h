/* BOTH GAMES | include > thanatos_jump_in_room_step_decls.h */
#ifndef THANATOS_JUMP_IN_ROOM_STEP_DECLS_H
#define THANATOS_JUMP_IN_ROOM_STEP_DECLS_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"
#include "enemy_update.h"
#include "game_enemies_thanatos_types.h"
#include "actor_step.h"
#include "enemy_splash.h"
#include "game_setup.h"
#include "regis_licker.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);
/* Its jump: how far it moves each frame (0xD58). */
typedef struct {
    u8 pad0[VER(0xD58, 0xD74)];
    f32 jump[3];        /* 0xD58 */
#ifdef VERSION_F2
    u8 unkD80[0xD88 - 0xD80];
    u8 routeNode;       /* 0xD88 */
#endif
} ThanatosJumpView;
#define JUMP(t) (((ThanatosJumpView *)(t))->jump)
/* match: the moves read the jump through a raw offset from 0xD54, the step before it. */
#define JUMP_RAW(t) ((f32 *)((u8 *)(t) + VER(0xD54, 0xD70)))

#endif
