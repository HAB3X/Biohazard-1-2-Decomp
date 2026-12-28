/* FILE 2 ONLY | include > effect_parent_bound_fade_f2.h */
#ifndef EFFECT_PARENT_BOUND_FADE_F2_H
#define EFFECT_PARENT_BOUND_FADE_F2_H

#include "rwork.h"
#include "common.h"
#include "effect.h"
#include "vu0.h"

/* The parts of an effect and their pictures. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} EffectPartSlots;

extern f32 D_00249290;
extern f32 D_00249198;
extern f32 D_002491B0;

void Effect_ReleaseParts();
s32 Effect_Free();
s32 Effect_SamplePartPose();
void Effect_AdjustPartFade(RenderWork *, f32);
void Effect_UpdateSimple();
u16 random_number();
Obj250L *Effect_Spawn();
void Effect_SetTint(Obj250L *, f32, f32, f32);

void Effect_UpdateParentBoundFadeAndEmit(Obj250L *e);

#endif
