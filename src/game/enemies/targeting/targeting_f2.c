/* FILE 2 ONLY | game > enemies > targeting > targeting_f2.c */
/* Enemies choosing a target, File 2: angles and views, picking a partner or another enemy as the target, and the list
   of enemies in use.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actord.h"
#include "gamedecl.h"
#include "thing.h"
#include "enemy.h"
#include "vu0.h"
#include "actor_steps_f2.h"
#include "engine_maths_decls.h"
#include "neptune_shark.h"

/* An enemy's interest numbers: a row of ten for each kind of target (players, partners, enemies). */
typedef struct ScoreTable {
    u8 pad0[0xC00];
    s16 value[16][10]; /* 0xC00 */
} ScoreTable;

extern u32 D_0073C200[];
extern u8 gNpcPool[][0x1180];
extern f32 D_24B134;
extern f32 gBestTargetDist;
extern u8 gBestTargetKind;
extern u8 gBestTargetIndex;
extern f32 D_24B13C;
extern ActorD gPlayers[];
extern ActorD *gEnemyList;
extern u8 D_00766730[];

/* Code note: the angle is declared as a two-byte number here (the definition takes a full-size one), which passes it
   as the original does (match: the angle parameter is declared s16 here, which gives the original's argument
   order). */
void Vec_StepForward10(f32 *out, s32 unused1, s32 unused2, s16 ang);
s32 func_00611900(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
s32 Char_IsOutOfGame(ActorD *p, s32 a);
f32 Enemy_MeasureNpcDistance(ActorD *t, s8 n);
s32 Char2_IsInMotion41(ActorD *a);

/* Returns the angle, seen from above, between the way an actor faces and the direction of a point.

   In: a, the actor; x and z, the point on the floor. Out: the angle (0x10000 is a full turn): small one way round, near
   0x10000 the other way. No decompiled code calls it yet.
   Name: worked out from what it does.

   Games: File 2 only.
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

/* Works out one frame's turn from one angle toward another.

   In: cur, the angle now; target, the angle wanted; step, the most to turn in one frame. Out: step (with the right
   sign) while more than that is left; 1 once less is left on the plus side; 0 when the angles are equal. On the minus
   side d is 0x8000 or more and step at most 0x7FFF, so it always answers -step and the "return -1" never runs (the
   original's code). step_actor_heading_to_point uses it each time it looks.
   Name: worked out from what it does.

   How the games differ: File 1's is Angle_TurnStepToward.

   Games: File 2 only.
   Versions: Japanese. */
s16 Enemy_GetTurnStep(s16 cur, u16 target, s16 step) {
    u16 d = target - cur;

    if (d == 0) {
        return 0;
    }
    if (d >= 0x8000) {
        if (step < d) {
            return -step;
        }
        return -1;
    }
    if (step < d) {
        return step;
    }
    step = 1;
    return step;
}

/* Tells whether an enemy notices someone, but only on the machine that runs the enemy: on any other player's machine
   it answers 0. The test itself is func_00611900, still in machine code, not decompiled yet (File 2's Enemy_Notices is
   another function, at 0x611720).

   When the game runs it: from room scripts that look for a player near an actor. In: t, the enemy; p, whom to test;
   a, b and c, passed on to the test. Out: the test's answer (not 0: noticed), or 0.
   Name: worked out from what it does.

   How the games differ: File 1's copy (targeting.c) asks Enemy_Notices.

   Games: File 2 only.
   Versions: Japanese. */
s8 Enemy_NoticesIfRunHere(Thing *t, void *p, s32 a, s32 b, f32 c) {
    if ((u8)Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    return func_00611900((ActorF2 *)t, (ActorF2 *)p, a, b, c);
}

/* Looks for a partner (NPC) for an enemy to go for.

   In: a, the enemy; limit, how much interest a partner must hold (a->unkC00[1] is its interest in each of the ten
   partners). Out: nothing; the pick is left in gBestTargetKind (1: a partner), gBestTargetIndex and gBestTargetDist.
   The first partner with enough interest is taken. A nearer one replaces it only if it is within 170 game units of the
   enemy's height, or the enemy has flag 0x40 (unkCB0 is File 2's enemyFlags: with 0x40 it skips the height test).
   When the game runs it: as an enemy picks a target (Enemy_PickTarget).
   D_24B134 and D_24B13C hold the distance and the height gap while it works.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PickNpcTarget(ActorD *a, s16 limit) {
    ActorD *npc;
    s16 j;
    f32 dist;

    for (j = 0; j < 10; j++) {
        npc = (ActorD *)gNpcPool[j];
        if (Char_IsOutOfGame(npc, 0) == 0) {
            if (limit < a->unkC00[1][j]) {
                D_24B134 = Enemy_MeasureNpcDistance(a, j);
                if (gBestTargetIndex == 0x7F) {
                    gBestTargetIndex = j;
                    gBestTargetKind = 1;
                    gBestTargetDist = D_24B134;
                } else {
                    dist = D_24B134;
                    if (!(gBestTargetDist <= dist)) {
                        D_24B13C = npc->pos[1] - a->pos[1];
                        if (D_24B13C < 0.0f) {
                            D_24B13C = D_24B13C * -1.0f;
                        }
                        if ((a->unkCB0 & 0x40) || D_24B13C < 170.0f) {
                            gBestTargetIndex = j;
                            gBestTargetDist = dist;
                            gBestTargetKind = 1;
                        }
                    }
                }
            }
        }
    }
}

/* Takes another enemy as the target, when this enemy's interest in it (unkC28) is over the limit.

   In: a, the enemy; limit, the interest it must be over. Out: nothing; gBestTargetKind becomes 2 (an enemy) and
   gBestTargetIndex the other enemy's number, from that enemy's set (unkC43 is the number of its row in gEnemySets).
   When the game runs it: as an enemy that may go for other enemies picks a target (Enemy_PickTarget, choices 3 to
   5).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PickEnemyTarget(ActorD *a, s16 limit) {
    if (a->unkC28 > limit) {
        gBestTargetKind = 2;
        gBestTargetIndex = gEnemySets[a->unkC43].obj;
    }
}

/* Tells whether an enemy may go for a player.

   What the player sees: an enemy leaves alone a player who is not in its room, is out of the game, is dying, or
   cannot be seen.
   In: a, the enemy; slot, the player's number (0 to 3). Out: 1 when it may; -1 when not. Each test below says what
   it rules out; where what a number does in the game is not known yet, the comment says so.
   When the game runs it: as an enemy picks a player (File 2's player pick, still in machine code).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_CanTargetPlayerF2(ActorD *a, s16 slot) {
    ActorD *e = &gPlayers[slot];

    if (e->room != a->room) { /* in another room */
        return -1;
    }
    if (Char_IsOutOfGame(e, 0) != 0) { /* out of the game */
        return -1;
    }
    if (e->unkBB8.word & 8) { /* status flag 8: one of the two "dying" flags */
        return -1;
    }
    if (Char2_IsInMotion41(e) != 0) { /* playing animation 0x41 (which one that is is not known yet) */
        return -1;
    }
    if (e->unkBBC.word & 0x10000) { /* flag 0x10000 of the second status word (not known yet) */
        return -1;
    }
    if (e->motionKind == 0xA) { /* motion kind 10 (not known yet) */
        return -1;
    }
    if (e->unkBE8 != 0) { /* the byte at 0xBE8 is set (not known yet) */
        return -1;
    }
    if ((e->unkCF0 & 0xFF000000) == 0) { /* fully see-through: the last of its four colour numbers, its opacity, is
                                              0 */
        return -1;
    }
    return 1;
}

/* Lists the enemies in use.

   When the game runs it: as the room's enemies are set up (Placement_SetUpRoomEnemies, after
   Placement_CreateRoomEnemies). Out: nothing; the list D_00766730 (room for 40 numbers)
   gets the numbers of the first ten enemies in use; the rest are 0xFF (empty).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ListActive(void) {
    ActorD *e = gEnemyList;
    s8 i;
    s8 j;
    u8 n;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            D_00766730[i * 10 + j] = 0xFF;
        }
    }
    n = 0;
    for (; e != NULL; e = e->next) {
        if (e->active != 0) {
            D_00766730[n++] = e->index;
            if (n >= 10) {
                break;
            }
        }
    }
}

#ifdef NON_MATCHING   /* a draft: not built yet (34 instructions against the original's 35) */
/* Lets an enemy's interest in one player, partner or enemy fade.

   In: t, the enemy's interest numbers; unused; kind picks one of eight speeds (the table D_0073C200); row and col say
   which number. Out: nothing; the interest drops by 2500 (0x9C4) divided by the speed number, plus 1, and is put
   back to 0 when it goes below 0 or reaches 8192 (0x2000).

   When the game runs it: as an enemy updates its interest, for each one it does not sense (no decompiled caller found
   yet).
   Code note: this copy does what the original does but does not yet rebuild the same machine code (the original
   works out where the number is kept in another order), so the build uses the original's code here.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_DecayInterest(ScoreTable *t, s32 unused, u8 kind, u8 row, u8 col) {
    s16 *p = &t->value[row][col];

    *p -= (s16)(0x9C4 / D_0073C200[kind & 7] + 1);
    if (*p < 0 || *p >= 0x2000) {
        *p = 0;
    }
}
#endif

/* Tells whether the direction from an actor to a point lies within a slice "range" wide, centred on heading 0 of the
   room. Despite the name, the actor's own heading is not used: the slice always faces the room's heading 0 (the
   original's code). A full turn is 0x10000.

   When the game runs it: from step_actor_heading_to_point. In: a, the actor; to, the point; range, the slice's width.
   Out: 1 when inside; 0 when outside.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_IsPointInHeadingRange(ActorD *a, f32 *to, u32 range) {
    s16 ang[4];

    Geom_PitchAndHeadingTo(ang, a->pos, to);
    return range >= (u16)((u16)ang[1] + (u16)(range >> 1));
}

/* Tells where a point lies in an actor's view.

   In: a, the actor (for the way it faces); from and to, the line to judge; range, how wide the view is (0x10000 is
   all round). Out: 0xFFFF for an all-round view. Otherwise the mark 0x8000 in the answer says "in view" and the low
   number the side:
   0x8002 in view, turned the plus way from straight ahead; 0x8001 in view, turned the minus way; 2 out of view on the
   plus side; 1 out of view on the minus side. Who calls it: not found in the decompiled code yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_GetViewSide(ActorD *a, f32 *from, f32 *to, u32 range) {
    s16 ang[4];
    u32 half;
    u16 d;

    if (range == 0x10000) {
        return 0xFFFF;
    }
    Geom_PitchAndHeadingTo(ang, from, to);
    half = range >> 1;
    d = ang[1];
    d += 0x10000 - (u16)a->rot[1];
    if (d < half) {
        return 0x8002;
    }
    if (d > 0x10000 - half) {
        return 0x8001;
    }
    if (d >= 0x8000) {
        return 1;
    }
    return 2;
}
