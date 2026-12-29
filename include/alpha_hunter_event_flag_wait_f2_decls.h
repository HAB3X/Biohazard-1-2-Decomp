/* FILE 2 ONLY | include > alpha_hunter_event_flag_wait_f2_decls.h */
#ifndef ALPHA_HUNTER_EVENT_FLAG_WAIT_F2_DECLS_H
#define ALPHA_HUNTER_EVENT_FLAG_WAIT_F2_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_enemies_alpha_hunter_types.h"

extern HunterWork *gHunterWork;

extern Vec3 gHunterLeapStep;

void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);

void flvecRotY(void *v, f32 angle);

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

s32 Coll_IsLineBlocked(const f32 *a, const f32 *b, s32 c, s32 d);

#endif
