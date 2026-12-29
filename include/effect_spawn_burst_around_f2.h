/* FILE 2 ONLY | include > effect_spawn_burst_around_f2.h */
#ifndef EFFECT_SPAWN_BURST_AROUND_F2_H
#define EFFECT_SPAWN_BURST_AROUND_F2_H

#include "common.h"
#include "effect.h"
#include "effect_table.h"

/* A kind of burst. */
typedef struct {
    u8 effect;          /* 0x00 */
    u8 count;           /* 0x01: the fewest pieces */
    u8 more;            /* 0x02: a mask: up to this many more, by chance */
    u8 looks[8];        /* 0x03: how a piece looks: one of these, by chance */
} AroundBurst;

extern AroundBurst gBurstsAround[];    /* by burst */

u16 random_number(s32 n);
Obj250L *Effect_AllocForId();
void Effect_SelectVariant();
void Effect_RunFragmentStep();
void Actor_DrawByKind();

void Effect_SpawnBurstAround(Vec3 *at, s32 dir, s32 burst);

#endif
