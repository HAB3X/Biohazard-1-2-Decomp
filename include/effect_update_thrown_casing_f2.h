/* FILE 2 ONLY | include > effect_update_thrown_casing_f2.h */
#ifndef EFFECT_UPDATE_THROWN_CASING_F2_H
#define EFFECT_UPDATE_THROWN_CASING_F2_H

#include "common.h"
#include "effect.h"
#include "effect_table.h"
#include "vu0.h"

extern Vec3 gCasingOffset[];   /* by casing: where it leaves the weapon */
extern f32 gCasingSpeedChanges[];    /* eight small changes of speed, from -0.3 to 0.3 */

u16 random_number(s32 n);
s32 Grid_ShortenSegment();
s32 Grid_FirstTriangleHit();
f32 Angle_Sin16(s16 a);
void attenuate_spatial_sound_and_request();
void request_class1_actor_sound_bank13();
s32 Effect_Free();

void Effect_UpdateThrownCasing(Obj250L *e);

#endif
