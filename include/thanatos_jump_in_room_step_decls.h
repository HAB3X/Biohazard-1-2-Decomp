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

#define JUMP(t) (((ThanatosJumpView *)(t))->jump)
/* match: the moves read the jump through a raw offset from 0xD54, the step before it. */
#define JUMP_RAW(t) ((f32 *)((u8 *)(t) + ENM_VER(0xD54, 0xD70)))

#endif
