// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_thrown_liquid_f2.c */
/* What File 2 shows of the liquid an enemy spits: where it leaves, its trail of drops, and where it lands. */

#include "common.h"
#include "effect_spawn_thrown_liquid.h"
#include "effect_table.h"
#include "enums/floor_kind.h"

/* Makes the effects of the liquid an enemy spits, for one stage of its flight: one effect where it leaves the mouth or
   lands, one on the water when there is water below, or five drops that trail behind it, each starting a little later
   than the one before. The enemy's type picks the effects, their size and their colour; an enemy that does not spit
   makes none. The place is the spit's own when none is given.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnThrownLiquid(DrawObjFull *enemy, Obj250L *spit, s32 stage, Vec3 *place, s32 delay) {
    Vec3 at;
    u8 floorKind;
    LiquidLook *look;
    s32 row;
    s32 i;
    s32 id;
    Obj250L *drop;

    if (stage >= LIQUID_STAGES || enemy->kind > 30) {
        return;
    }
    row = D_006D5460[enemy->kind];
    if (row < 0 || (id = D_006D53E0[row][stage]) == 0xFFFF) {
        return;
    }
    look = &D_006D5400[row];
    if (place == NULL) {
        place = &spit->pos;
    }
    at = *place;
    switch (stage) {
    case LIQUID_ON_WATER:
        at.y += 200.0f;
        at.y = Coll_GetFloorHeight(&at.x, &floorKind, FLOOR_KIND_WATER);
        at.y += 2.9f; /* just above the surface */
        if (floorKind != FLOOR_KIND_WATER) {
            break;
        }
        /* no break: over water, one effect like the others */
    case LIQUID_LEAVES:
    case LIQUID_LANDS:
        Effect_InitScaledAndTinted(Effect_SpawnStandard(NULL, &at.x, gEffectMasks[id], id, 0, 0x1A193), stage, delay,
                                   &look->size);
        break;
    case LIQUID_DROPS:
        for (i = 0; i < 5; i++) {
            drop = Effect_Spawn(NULL, &at.x, 0, id, 0, 0x1A193, func_005488B0);
            if (drop != NULL) {
                Effect_InitScaledAndTinted(drop, stage, delay, &look->size);
                drop->unk5 = i;
                drop->target = spit;
                drop->unk_28 = enemy;
                drop->pos = at;
                drop->speed = spit->speed;
                drop->gain = spit->gain;
                *(EffectTurn *)drop->rot = *(EffectTurn *)spit->rot;
                drop->unk32[0] = enemy->kind;
                drop->timer0 += (s16)(D_0023A7C8[row] * i);
            }
        }
        break;
    default:
        return;
    }
}
