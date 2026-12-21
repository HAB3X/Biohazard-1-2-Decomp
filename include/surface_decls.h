#ifndef SURFACE_DECLS_H
#define SURFACE_DECLS_H

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "giant_spider.h"
#include "thing.h"

void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(Enemy *t, f32 speed);
extern f32 D_00239E14;
extern f32 D_00239E58;
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Char_BounceHeadingOffWall(Enemy *t, f32 *v);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
void GiantSpider_PlayWalkOrStandMotion(Thing *t, s8 k);
void flmatInit(f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flmatCopy(f32 *dst, const f32 *src);
void flQuatCnv(f32 *q, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
s32 func_00346C50(const f32 *from, const f32 *to);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

#endif
