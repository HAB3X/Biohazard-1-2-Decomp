/* BOTH GAMES | include > effect_big_body_splashes_decls.h */
#ifndef EFFECT_BIG_BODY_SPLASHES_DECLS_H
#define EFFECT_BIG_BODY_SPLASHES_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_effects_file_types.h"
#include "game_effects_types.h"
#include "model.h"

extern u16 D_0048AEAA[];
extern SplashBone D_006D8478[];     /* the eleven bones of a player that splash */
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];
void Effect_UpdateSimple(Obj250L *p);
s32 Effect_Free(Obj250L *p);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

void Effect_UpdateBigBodySplashes(Obj250L *e);

#endif
