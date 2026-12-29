/* BOTH GAMES | include > effect_spawn_thrown_liquid.h */
#ifndef EFFECT_SPAWN_THROWN_LIQUID_H
#define EFFECT_SPAWN_THROWN_LIQUID_H

#include "common.h"
#include "effect.h"
#include "object.h"
#include "thing.h"

/* The points in the flight of an enemy's spit that have effects. */
enum LiquidStage {
    LIQUID_LEAVES = 0,      /* where it leaves the mouth */
    LIQUID_DROPS = 1,       /* five drops that trail behind it */
    LIQUID_LANDS = 2,       /* where it lands */
    LIQUID_ON_WATER = 3,    /* where it lands on water */
    LIQUID_STAGES
};

/* How an enemy's liquid looks. Effect_InitScaledAndTinted reads it as six numbers. */
typedef struct {
    f32 size;           /* 0x00: 1 leaves the effect's own size */
    f32 tinted;         /* 0x04: 0 leaves the effect's own colour and fade */
    f32 colour[3];      /* 0x08: red, green, blue */
    f32 fade;           /* 0x14: how solid it is */
} LiquidLook;           /* 0x18 */

extern s8 gLiquidRowOfEnemy[];         /* by enemy type: its row in the tables below; below 0, it does not spit */
extern u16 gLiquidEffects[][LIQUID_STAGES]; /* by row and stage: the effect, 0xFFFF for none */
extern LiquidLook gLiquidLooks[]; /* by row */
extern u8 gLiquidDropDelay[8];        /* by row: frames between one drop and the next */
extern u8 gEffectMasks[];

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
/* match: these take their numbers as an s16 or a u8. Declared so here, the calls narrow them and are two instructions
   longer than the original's, which therefore did not see those types. */
void Effect_InitScaledAndTinted();
Obj250L *Effect_SpawnStandard();
Obj250L *Effect_Spawn();
void Effect_RunSpitDropStep(Thing *t);

void Effect_SpawnThrownLiquid(DrawObjFull *enemy, Obj250L *spit, s32 stage, Vec3 *place, s32 delay);

#endif
