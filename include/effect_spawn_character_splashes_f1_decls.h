/* FILE 1 ONLY | include > effect_spawn_character_splashes_f1_decls.h */
#ifndef EFFECT_SPAWN_CHARACTER_SPLASHES_F1_DECLS_H
#define EFFECT_SPAWN_CHARACTER_SPLASHES_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_effects_file_types.h"
#include "game_effects_types.h"



extern s8 gSplashBoneSets[VER(4, 8)][2];
extern u16 D_0048AEAA[];
extern SplashBone gSplashBones[];
extern f32 D_006D8580[][3];
void Effect_UpdateSimple(Obj250L *p);
s32 Effect_Free(Obj250L *p);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags, void *update);
extern u8 gEffectMasks[];

#endif
