/* FILE 2 ONLY | include > effect_big_body_splashes_f2.h */
#ifndef EFFECT_BIG_BODY_SPLASHES_F2_H
#define EFFECT_BIG_BODY_SPLASHES_F2_H

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "effect_parts.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"
#include "batch_gameplay_step.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "engine_maths_decls.h"
#include "crow_actions.h"
#include "game_effects_decls.h"
#include "game_effects_file_types.h"
#include "world_state.h"
#include "actor_f2.h"

/* A bone that makes splashes: how far under and over the water, and how big. */
typedef struct {
    s32 bone;           /* 0x00 */
    f32 lo;             /* 0x04 */
    f32 hi;             /* 0x08 */
    Vec3 size;          /* 0x0C */
} BodySplashBone;

/* Where the bones were, and how long until the next splash of each. */
typedef struct {
    Vec3 prev[11];      /* 0x00 */
    s8 waitA[11];       /* 0x84 */
    s8 waitB[11];       /* 0x8F */
} BodySplashMarks;

/* A model, as far as its bones. */
typedef struct {
    u8 a[0x820];
    Mat44 *world[1];
} WadingModel;

extern u16 D_3137BC[];
extern BodySplashBone D_006D8478[];
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];
extern u16 D_0049010A[];

void Effect_UpdateSimple(Obj250L *e);

void Effect_UpdateBigBodySplashes(Obj250L *e);

#endif
