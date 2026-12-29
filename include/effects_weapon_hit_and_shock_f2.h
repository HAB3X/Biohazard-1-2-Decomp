/* FILE 2 ONLY | include > effects_weapon_hit_and_shock_f2.h */
#ifndef EFFECTS_WEAPON_HIT_AND_SHOCK_F2_H
#define EFFECTS_WEAPON_HIT_AND_SHOCK_F2_H

#include "common.h"
#include "enums/actor_type.h"
#include "contact_effects_and_flicker_f2.h"

/* How big the sparks are, by where they are. */
typedef struct {
    f32 size[11];
} ShockSizes;

/* Where the sparks are: the bone, and how many. */
typedef struct {
    s32 bone;
    s32 count;
} ShockPlace;

/* A model, as far as its bones. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *world[1];
} ShockedModel;

#define WEAPON_HIT_ROWS 72      /* weapon kinds the hit table has a row for */
extern s16 gWeaponHitEffects[];        /* the hit effect of each weapon kind (WEAPON_HIT_*) */
extern Vec3 gBulletHitOffset;         /* how far the spot of a hit is moved, seen from the hit's own turn */
/* Each enemy type's row of the next table (-1: the sparks are where it was hit; -2: it gets none). */
extern s8 gShockRowOfEnemy[];
extern ShockPlace gShockedEnemies[];
extern ShockSizes D_00719E20;

void Effect_SetTint(Obj250L *, f32, f32, f32);
void Light_SpawnFlashAtPos(Vec3 *pos);
void Effect_WaitThenStart(Obj250L *e);

void Effect_SpawnWeaponHit(ActorF2 *o, Mat44 *m, f32 *pos, s32 weapon);
void Effect_SpawnShockSparks(ActorF2 *o, f32 *pos);

#endif
