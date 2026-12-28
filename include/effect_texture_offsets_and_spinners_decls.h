/* BOTH GAMES | include > effect_texture_offsets_and_spinners_decls.h */
#ifndef EFFECT_TEXTURE_OFFSETS_AND_SPINNERS_DECLS_H
#define EFFECT_TEXTURE_OFFSETS_AND_SPINNERS_DECLS_H

#include "common.h"
#include "thing.h"

s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
#endif
