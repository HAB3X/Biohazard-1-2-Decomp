/* BOTH GAMES | include > effect_hit_on_random_body_part_decls.h */
#ifndef EFFECT_HIT_ON_RANDOM_BODY_PART_DECLS_H
#define EFFECT_HIT_ON_RANDOM_BODY_PART_DECLS_H

#include "common.h"
#include "object.h"
#include "vu0.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#endif

/* A model, as far as its bones. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *bones[1];
} HitModel;

/* A bone to show a hit at, and how far from it. */
typedef struct {
    u8 bone;
    s8 z;
} HitBone;

/* By the hit's motion: four bones to choose from. */
#ifdef VERSION_F2
extern HitBone gHitEffectBones[][4];
#else
extern HitBone gHitEffectBones[][4];
#endif

u16 random_number(s32 n);
void *Char_Get(u8 type, u8 n);
void Effect_SpawnContactByKind();
#ifdef VERSION_F2
void Effect_SpawnTintedAtSurface(DrawObjFull *o, f32 *pos);
void Effect_SpawnShockSparks(ActorF2 *o, f32 *pos);
#else
void spawn_surface_effect1e(void *o, f32 *pos);
void Effect_SpawnShockSparks(DrawObjFull *o);
#endif

void Effect_HitOnRandomBodyPart(DrawObjFull *o);

#endif
