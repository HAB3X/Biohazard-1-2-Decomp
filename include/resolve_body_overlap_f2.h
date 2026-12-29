/* FILE 2 ONLY | include > resolve_body_overlap_f2.h */
#ifndef RESOLVE_BODY_OVERLAP_F2_H
#define RESOLVE_BODY_OVERLAP_F2_H

#include "common.h"
#include "object.h"
#include "vu0.h"
#include "hit_shapes.h"
#include "enums/actor_type.h"

extern s16 gPushEntryCount;
extern f32 kEpsilon;

void *memset(void *, s32, u32);

u8 resolve_body_overlap(DrawObjFull *o, HitShape *shape, u16 mask, s8 i);

#endif
