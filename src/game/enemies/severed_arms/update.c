/* BOTH GAMES | game > enemies > severed arms > update.c */
/* Severed arms. Dispatch the action and update the joints. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "severed_arms.h"
#include "actord.h"

#ifdef VERSION_F2
#define func_006BBBD0 func_006CBA10
#define D_006FD178 D_0073E0E8
#endif


extern Vec3 D_006FD178;

void func_006BBBD0(Thing *t);
