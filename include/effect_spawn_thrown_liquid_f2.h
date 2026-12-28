/* FILE 2 ONLY | include > effect_spawn_thrown_liquid_f2.h */
#ifndef EFFECT_SPAWN_THROWN_LIQUID_F2_H
#define EFFECT_SPAWN_THROWN_LIQUID_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"

typedef struct {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 z;              /* 0x04 */
    s16 w;              /* 0x06 */
} LiquidTurn;

typedef struct {
    u8 unk0[0x18];
} TintSet;

extern u8 gEffectMasks[];
extern f32 D_00249190;
extern s8 D_006D5460[];
extern u16 D_006D53E0[][4];
extern TintSet D_006D5400[];
extern u8 D_0023A7C8[8];

f32 Coll_GetFloorHeight();
Obj250L *Effect_Spawn();
Obj250L *Effect_SpawnStandard();
void func_005488B0();

void Effect_SpawnThrownLiquid(DrawObjFull *o, ActorF2 *who, s32 kind, Vec3 *spot, s32 extra);

#endif
