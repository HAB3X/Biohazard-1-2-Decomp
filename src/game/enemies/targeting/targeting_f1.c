/* FILE 1 ONLY | game > enemies > targeting > targeting_f1.c */
/* Angles, distances and choosing who to attack. */

#include "common.h"
#include "actord.h"
#include "thing.h"
#include "vu0.h"
#include "gamedecl.h"
#include "engine_maths_decls.h"

extern u8 gNpcPool[10][0x1170];
extern f32 D_0023BEE4;
extern f32 gBestTargetDist;
extern u8 gBestTargetKind;
extern u8 gBestTargetIndex;
extern f32 D_0023BEE8;
extern u32 D_006FB4C0[];

/* match: the angle parameter is declared s16 here (the definition takes s32), which gives the original's argument
   order. */
void Vec_StepForward10(f32 *out, s32 unused1, s32 unused2, s16 ang);
s32 Char_IsOutOfGame(void *o, s32 a);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);

/* The angle, seen from above, from the enemy's heading to the direction of (x, z): positive one way round, negative the
   other.
   File 1 only. */
s16 Enemy_GetAngleToPoint(Actor *a, f32 x, f32 z) {
    f32 cosA;
    f32 sinA;
    f32 rad;
    f32 dx;
    f32 dz;
    f32 to[3];
    f32 fwd[3];
    f32 out[3];
    s16 angle;

    to[0] = x - a->pos[0];
    to[1] = 0.0f;
    to[2] = z - a->pos[2];
    dx = to[0];
    dz = to[2];
    Vec_StepForward10(out, 5, 0, a->rot[1]);
    fwd[0] = out[0];
    fwd[1] = 0.0f;
    fwd[2] = out[2];
    flvecNormalize(to);
    flvecNormalize(fwd);
    angle = flConvertRtoS(flArcCos(flvecInnerProduct(to, fwd)));
    rad = flConvertStoR((u16)a->rot[1]);
    cosA = flCos(rad);
    sinA = flSin(rad);
    if (cosA * dx - sinA * dz < 0.0f) {
        angle = 0x10000 - angle;
    }
    return angle;
}

/* Looks through the ten NPCs for the nearest one that t knows well enough (its interest in the NPC above range)
   and keeps it as the best target; a nearer one only replaces the first found when t has flag 0x40 or the height
   between them is under 170.
   File 1 only. */
void Enemy_PickNpcTarget(Thing *t, s16 range) {
    u8 *npc;
    s16 i;

    for (i = 0; i < 10; i++) {
        npc = gNpcPool[i];
        if (Char_IsOutOfGame(npc, 0) != 0) {
            continue;
        }
        if (range < t->interest[1][i]) {
            D_0023BEE4 = Enemy_MeasureNpcDistance(t, i);
            if (gBestTargetIndex == 0x7F) {
                gBestTargetIndex = i;
                gBestTargetKind = 1;
                gBestTargetDist = D_0023BEE4;
            } else if (gBestTargetDist > D_0023BEE4) {
                D_0023BEE8 = *(f32 *)(npc + 0x3C) - t->pos[1];
                if (D_0023BEE8 < 0.0f) {
                    D_0023BEE8 = D_0023BEE8 * -1.0f;
                }
                if ((t->enemyFlags & 0x40) || D_0023BEE8 < 170.0f) {
                    gBestTargetIndex = i;
                    gBestTargetDist = D_0023BEE4;
                    gBestTargetKind = 1;
                }
            }
        }
    }
}

#ifdef NON_MATCHING   /* 25 of 34 instructions differ: the original masks divisorIdx first, adds the group and slot
                         offsets in another order and folds 0xBF8 into the load and the store */
/* Lowers how well t knows a player (group 0) or NPC (group 1), by a step that shrinks as the divisor grows; it goes
   back to 0 when it leaves 0 to 0x1FFF.
   File 1 only. */
void Enemy_DecayInterest(Thing *t, s32 unused, u8 divisorIdx, u8 group, u8 slot) {
    t->interest[group][slot] = t->interest[group][slot] - (s16)(0x9C4 / D_006FB4C0[divisorIdx] + 1);
    if (t->interest[group][slot] < 0 || t->interest[group][slot] >= 0x2000) {
        t->interest[group][slot] = 0;
    }
}
#endif
