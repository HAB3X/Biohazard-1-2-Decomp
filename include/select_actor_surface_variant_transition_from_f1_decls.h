/* BOTH GAMES | include > select_actor_surface_variant_transition_from_f1_decls.h */
#ifndef SELECT_ACTOR_SURFACE_VARIANT_TRANSITION_FROM_F1_DECLS_H
#define SELECT_ACTOR_SURFACE_VARIANT_TRANSITION_FROM_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* Where the target is, as GammaHunter_TryLeapByWater tells it apart. */
enum GammaTargetPlace {
    TARGET_ON_LAND = 0,
    TARGET_IN_DEEP_WATER = 1,   /* in the water, on a floor of kind 3 */
    TARGET_CROUCHED = 2         /* what it does is kind 0x31 (motionKind) */
};

extern Options gOptions;
s8 Coll_IsBlockedOnGrid0(f32 *from, f32 *to, s32 mask, s32 a, s32 *hit);
u16 random_number(s32 n);
#endif
