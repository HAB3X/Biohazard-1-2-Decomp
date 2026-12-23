/* BOTH GAMES | include > player_41_f2_decls.h */
#ifndef PLAYER_41_F2_DECLS_H
#define PLAYER_41_F2_DECLS_H

#include "common.h"

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub();
s32 Grid_ShortenSegment(const f32 *from,
const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
extern u8 D_0048BF50[];

#endif
