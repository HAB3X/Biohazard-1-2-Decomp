/* BOTH GAMES | include > surface_decls.h */
#ifndef SURFACE_DECLS_H
#define SURFACE_DECLS_H

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "giant_spider.h"
#include "thing.h"

void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
extern f32 D_00239E14;
extern f32 D_00239E58;
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Char_BounceHeadingOffWall(Actor *t, f32 *v);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
void GiantSpider_PlayWalkOrStandMotion(Thing *t, s8 k);
void flmatInit(void *m);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void flmatCopy(void *dst, void *src);
void flQuatCnv(f32 *q, void *m);
void flmatMul33_2(void *a, void *b);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flvecApplyMat33(void *out, void *v, void *m);
f32 flvecInnerProduct(const void *lpvec1, const void *lpvec2);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

#endif
