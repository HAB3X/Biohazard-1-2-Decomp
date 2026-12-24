/* BOTH GAMES | include > gamma_hunter_knockback_fly_decls.h */
#ifndef GAMMA_HUNTER_KNOCKBACK_FLY_DECLS_H
#define GAMMA_HUNTER_KNOCKBACK_FLY_DECLS_H

#include "common.h"
#include "thing.h"

extern Vec3 D_006D6350;
u16 Enemy_GetBearingToPlayer(Thing *t, s8 player);
void PointToPoint(f32 *out, f32 *a, f32 *b);
#endif
