/* FILE 2 ONLY | include > coll_triangle_counts_f2.h */
#ifndef COLL_TRIANGLE_COUNTS_F2_H
#define COLL_TRIANGLE_COUNTS_F2_H

#include "common.h"
#include "coll_grid.h"
#include "ver.h"
#include "vu0.h"
#include "object.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "dog_f1.h"
#include "engine_maths_decls.h"
#include "game_rooms_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "game_rooms_collision_decls.h"
#include "collision_decls.h"

extern u8 D_004747C0[0x10][0x60];



s32 Coll_TriangleCounts(CollTri *t, u32 want, u32 skip, s32 open);

#endif
