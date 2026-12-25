/* FILE 1 ONLY | game > enemies > targeting > targeting_f1.c */
/* Enemies choosing a target, File 1: the angle to a point, picking a partner (NPC) as the target, and letting interest
   fade.

   Games: File 1 only.
   Versions: Japanese. */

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

/* Code note: the angle is declared as a two-byte number here (the definition takes a full-size one), which passes it
   as the original does (match: the angle parameter is declared s16 here, which gives the original's argument
   order). */
void Vec_StepForward10(f32 *out, s32 unused1, s32 unused2, s16 ang);
s32 Char_IsOutOfGame(void *o, s32 a);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);

/* Returns the angle, seen from above, between the way an actor faces and the direction of a point.

   In: a, the actor; x and z, the point on the floor. Out: the angle (0x10000 is a full turn): small one way round, near
   0x10000 the other way. No decompiled code calls it yet.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

    /* The line to the point and the line straight ahead, both on the flat and of length 1. */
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
    /* The angle between the two lines (always 0 to half a turn), then which side the point is on: for one side, count
       the angle the other way round. */
    angle = flConvertRtoS(flArcCos(flvecInnerProduct(to, fwd)));
    rad = flConvertStoR((u16)a->rot[1]);
    cosA = flCos(rad);
    sinA = flSin(rad);
    if (cosA * dx - sinA * dz < 0.0f) {
        angle = 0x10000 - angle;
    }
    return angle;
}

/* Looks for a partner (NPC) for an enemy to go for.

   In: t, the enemy; range, how much interest a partner must hold. Out: nothing; the pick is left in gBestTargetKind (1:
   a partner), gBestTargetIndex and gBestTargetDist. The first partner with enough interest is taken. A nearer one
   replaces it only if it is within 170 game units of the enemy's height, or the enemy has flag 0x40 (it skips the
   height test). D_0023BEE4 and D_0023BEE8 are shared scratch numbers: the distance and the height gap. The partner's
   height is its place's second number (at 0x3C of its data).
   When the game runs it: as an enemy picks a target (Enemy_PickTarget).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
/* Lets an enemy's interest in one player or partner fade.

   In: t, the enemy; unused; divisorIdx picks one of eight speeds (D_006FB4C0); group 0 is players, 1 partners; slot is
   which one. Out: nothing; the interest drops by 2500 divided by the speed number, plus 1. If that takes it below 0,
   or it was 0x2000 (8192) or more, it is put back to 0.
   When the game runs it: as an enemy updates its interest, for each player or partner it does not sense (no decompiled
   caller found yet).

   Code note: this C does what the original does, but does not yet rebuild the same machine code (the line above),
   so the build uses the original's code here.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_DecayInterest(Thing *t, s32 unused, u8 divisorIdx, u8 group, u8 slot) {
    t->interest[group][slot] = t->interest[group][slot] - (s16)(0x9C4 / D_006FB4C0[divisorIdx] + 1);
    if (t->interest[group][slot] < 0 || t->interest[group][slot] >= 0x2000) {
        t->interest[group][slot] = 0;
    }
}
#endif
