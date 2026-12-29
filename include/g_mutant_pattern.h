/* BOTH GAMES | include > g_mutant_pattern.h */
#ifndef G_MUTANT_PATTERN_H
#define G_MUTANT_PATTERN_H

#include "common.h"
#include "ver.h"

extern u8 gGMutantMovePatterns[4][6];
extern u16 D_0070BF30[64];

s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);



#endif
