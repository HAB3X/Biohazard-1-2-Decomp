/* BOTH GAMES | include > licker_hold_target_step_decls.h */
#ifndef LICKER_HOLD_TARGET_STEP_DECLS_H
#define LICKER_HOLD_TARGET_STEP_DECLS_H

#include "common.h"
#include "game_enemies_licker_types.h"
#include "world_state.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "actor_step.h"
#include "gamma_hunter_f1.h"
#include "actor_motion_step.h"
#include "game_enemies_licker_decls.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "gamma_hunter.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_licker.h"
#include "enums/scenario.h"

s16 Licker_GetFacingAngle(Thing *t);
void Licker_SetMotion(Thing *t, s32 motion,
                                                                                     f32 start);
void Task_CopyMatricesScaledByFrame();
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
#ifdef VERSION_F2
void Licker_SetMotionF2(Thing *t, s32 motion, f32 start);
void Licker_StartActionSavingOld();
#endif

#endif
