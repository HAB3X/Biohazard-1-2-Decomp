/* FILE 2 ONLY | include > effect_follow_then_fall_off_f2.h */
#ifndef EFFECT_FOLLOW_THEN_FALL_OFF_F2_H
#define EFFECT_FOLLOW_THEN_FALL_OFF_F2_H

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "game_effects_shared_types.h"
#include "effect_parts.h"
#include "effect_child_pose.h"
#include "engine_maths_decls.h"

/* The parts of an effect and the motions they follow. */
typedef struct {
    s16 ids[16];
    ChildXform *parts[16];
} FollowParts;



void Effect_ReleaseParts(Obj250L *e);
void Eff_StepBoneFollow65Children(Obj250L *e);

void Effect_FollowThenFallOff(Obj250L *e);

#endif
