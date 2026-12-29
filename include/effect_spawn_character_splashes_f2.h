/* FILE 2 ONLY | include > effect_spawn_character_splashes_f2.h */
#ifndef EFFECT_SPAWN_CHARACTER_SPLASHES_F2_H
#define EFFECT_SPAWN_CHARACTER_SPLASHES_F2_H

#include "common.h"
#include "effect.h"
#include "game_effects_file_types.h"
#include "game_effects_types.h"
#include "vu0.h"

/* The matrices of a character's bones, in its model. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *bones[1];    /* 0x820 */
} WadingModel;

/* The first bone of a set, and how many. */
typedef struct {
    s8 first;
    s8 n;
} SplashBoneSet;

extern SplashBoneSet gSplashBoneSets[];
extern SplashBone gSplashBones[];
extern Vec3 D_0071A790[];   /* by bone of set 1: where on the bone the splash is */
extern u8 gEffectMasks[];
extern u16 D_0048AEAA[];    /* bit 0x1 off: no character makes these splashes */

s32 Effect_Free();
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 Math_SafeSqrt(f32);
u16 random_number(s32 n);
void Effect_SetDefaultTint(Obj250L *e);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_UpdateSimple(Obj250L *e);

void Effect_SpawnCharacterSplashes(Obj250L *e);

#endif
