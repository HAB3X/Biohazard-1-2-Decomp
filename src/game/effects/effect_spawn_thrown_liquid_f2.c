// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_thrown_liquid_f2.c */
/* What File 2 shows when a thrown bottle breaks and flies on. */

#include "common.h"
#include "effect_spawn_thrown_liquid_f2.h"

/* Makes the effects of a thrown bottle: 0 where it breaks, 1 the five drops that fly on, 2 where they land, 3 on water.
   File 2 only. */
void Effect_SpawnThrownLiquid(DrawObjFull *o, ActorF2 *who, s32 kind, Vec3 *spot, s32 extra) {
    Vec3 at;
    u8 floor;
    TintSet *tint;
    s32 row;
    s32 i;
    s32 id;
    Obj250L *e;

    if (kind > 3 || o->kind > 30) {
        return;
    }
    row = D_006D5460[o->kind];
    if (row < 0 || (id = D_006D53E0[row][kind]) == 0xFFFF) {
        return;
    }
    tint = &D_006D5400[row];
    if (spot == NULL) {
        spot = (Vec3 *)who->pos;
    }
    at = *spot;
    switch (kind) {
    case 3:
        at.y += 200.0f;
        at.y = Coll_GetFloorHeight(&at, &floor, 0x81);
        at.y += D_00249190;
        if (floor != 0x81) {
            break;
        }
    case 0:
    case 2:
        Effect_InitScaledAndTinted(Effect_SpawnStandard(NULL, &at, gEffectMasks[id], id, 0, 0x1A193), kind, extra,
                                   tint);
        break;
    case 1:
        for (i = 0; i < 5; i++) {
            e = Effect_Spawn(NULL, &at, 0, id, 0, 0x1A193, func_005488B0);
            if (e != NULL) {
                Effect_InitScaledAndTinted(e, kind, extra, tint);
                e->unk5 = i;
                e->target = who;
                e->unk_28 = o;
                *(Vec3 *)&e->pos = at;
                *(Vec3 *)&e->unk_C0 = *(Vec3 *)who->velocity;
                *(Vec3 *)&e->unkCC = *(Vec3 *)&who->unkCC;
                *(LiquidTurn *)e->unk90 = *(LiquidTurn *)who->rot;
                e->unk32[0] = o->kind;
                e->timer0 += (s16)(D_0023A7C8[row] * i);
            }
        }
        break;
    default:
        return;
    }
}
