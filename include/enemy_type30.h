/* BOTH GAMES | include > enemy_type30.h */
#ifndef TYPE_30_H
#define TYPE_30_H

#include "common.h"
#include "enemy.h"
#include "thing.h"

extern u8 gFrameStep;
extern Vec3 gEnemy30LeapDistances;
extern Vec3 gEnemy30LeapHeights;
extern Vec3 gEnemy30LeapStartOffset;
extern Vec3 gEnemy30FallBackStep;

f32 flvecCalcLength(const void *lpvec);
f32 derive_ballistic_duration_and_step(Thing *t, f32 h, f32 v);

void Enemy30_LeapAtTarget(Enemy *t);
void Enemy30_FallOffTarget(Enemy *t);

#endif
