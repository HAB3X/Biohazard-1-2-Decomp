/* FILE 2 ONLY | include > actor_start_whole_model_motion_f2.h */
#ifndef ACTOR_START_WHOLE_MODEL_MOTION_F2_H
#define ACTOR_START_WHOLE_MODEL_MOTION_F2_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "enemy_splash.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"
#include "capcom/common_9.h"
#include "alpha_hunter_actions.h"
#include "collection_f2.h"
#include "enemy_update.h"
#include "giant_moth.h"
#include "game_setup.h"
#include "game_effects_pool_decls.h"
#include "shared_types.h"
#include "game_items_types.h"
#include "game_partner_ai_decls.h"
#include "game_effects_decls.h"
#include "game_player_movement_decls.h"
#include "game_player_push_and_scripted_decls.h"
#include "game_player_decls.h"
#include "player_3_decls.h"
#include "curve_matrix.h"
#include "enums/actor_type.h"
#include "game_player_types.h"

typedef struct {
    u8 unk0[0x70];
    Vec3f delta;
} WholeMotionRoot;

typedef struct {
    void *anim;
    WholeMotionRoot *root;
} WholeMotion;

typedef struct {
    u8 unk0[0x4E4];
    Vec3f v[4];
} RootMotionView;

s32 bind_motion_offsets_to_nodes();
s32 flCalcTransVelocity(f32, f32, f32 *, FlBone *);

void Actor_StartWholeWholeMotion(DrawObjFull *o, u16 *ids, s32 motion, f32 start, f32 blend);

#endif
