/* BOTH GAMES | game > enemies > targeting > targeting_angles.c */
/* Angles, distances and choosing who to attack. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "vu0.h"
#include "enemy_angles.h"
#include "batch_gameplay_step.h"
#include "enemy_hit.h"
#include "alpha_hunter_actions.h"
#include "enemy_ai.h"
#include "game_enemies_targeting_decls.h"


s32 Enemy_GetRawPlayerAngle(Actor *t, s8 p);
void get_angles_between_characters(DrawObjFull *o, DrawObjFull *p, s16 *ang);

/* Queues the enemy for this frame's later work (request 2, 7), unless bit 2 of 0x54A says not.
   Both games. */
void enqueue_work_pointer_with_tags2_7(Thing *t) {
    if (!(t->moveFlags & 4)) {
        register_hit_entry(t, 2, 7);
        return;
    }
}

/* One of the eight waits in row of D_006F7700 at random, in game frames (at least 1).
   match: the random number is masked into a u16 before the table is read, and the division is on its own line.
   Both games. */
s16 Enemy_PickRandomWait(u8 row) {
    u16 r = random_number(1) & 7;
    s16 v = D_006F7700[row][r];

    v /= gFrameStep;
    if (v == 0) {
        v = 1;
    }
    return v;
}

#ifdef NON_MATCHING   /* 11 of 29 instructions differ: the division's registers (v0 and v1 swapped) and the order of the
#endif

#ifdef NON_MATCHING   /* 8 of 36 instructions differ: the copy of the difference and the limit's sign test use other
                         registers (the original keeps the difference in a0 and tests it with bgez) */
/* How far to turn from one angle towards another this time: limit, or a single unit once less than limit is left; 0
   when they are equal.
   File 1 only. */
s16 Angle_TurnStepToward(s16 from, s16 to, s16 limit) {
    s16 d = to - from;
    s16 ad;

    if (d == 0) {
        return 0;
    }
    if (d < 0) {
        ad = -d;
    } else {
        ad = d;
    }
    if (ad < limit) {
        if (d < 0) {
            return -1;
        }
        return 1;
    }
    if (d < 0) {
        limit = -limit;
    }
    return limit;
}
#endif

/* Turns the vector v by three angles into out.
   Both games. */
void Vec_RotateByAngles(Angles16 ang, f32 *v, f32 *out) {
    Vec3 in;
    f32 res[3];
    Mat44 m;

    in = *(Vec3 *)v;
    Mtx_SetAngles(ang.x, ang.y, ang.z, &m);
    flvecApplyMat33(res, (f32 *)&in, (f32 *)&m);
    *(Vec3 *)out = *(Vec3 *)res;
}

/* The direction of player t from o, by the relation table, counted from a quarter turn before o's heading: under
   0x8000 is in front of it.
   Both games. */
/* match: Enemy_GetRawPlayerAngle is declared s32 here, as the original masks its result with andi. */
u16 Enemy_BearingToPlayer(DrawObjFull *o, u8 *t) {
    return (s16)(u16)Enemy_GetRawPlayerAngle(&o->actor, (s8)t[3]) - (o->unk92 - 0x4000);
}

/* The direction from o to t, measured now, counted from a quarter turn before o's heading: under 0x8000 is in front of
   it.
   Both games. */
u16 return_geometric_target_bearing_relative(DrawObjFull *o, DrawObjFull *t) {
    s16 ang[3];

    get_angles_between_characters(o, t, ang);
    return ang[1] - (o->unk92 - 0x4000);
}

/* The direction of player t from o, by the relation table, counted from an eighth of a turn before o's heading: under
   0x4000 is within 45 degrees of it.
   File 1 only. */
u16 return_cached_target_bearing_relative(DrawObjFull *o, u8 *t) {
    s16 a = Enemy_GetRawPlayerAngle(&o->actor, (s8)t[3]);
    s16 b = o->unk92 - 0x2000;
    return (s16)(a - b);
}

/* Starts contact effect 0 at pos, turned by three angles.
   Both games. */
void Effect_StartContactEffect0(f32 *pos, s16 *angles) {
    Mat44 m;

    flmatInit((f32 *)&m);
    Mtx_SetAngles(angles[0], angles[1], angles[2], &m);
    dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(0, &m, pos, 1);
}

/* No effect for hit kind zero.
   Both games. */
void Enemy_NoHitEffect(Thing *t, u8 enemyType) {
}

/* Whether enemy a can pick player idx: 1 when they are in the same room and the player is in the game, without status 8
   and not in motion 10 or (as character 2) 0x41; otherwise -1.
   File 1 only. */
s32 Enemy_CanTargetPlayer(DrawObjFull *a, s16 idx) {
    DrawObjFull *p = &gPlayers[idx];

    if (p->room != a->room) {
        return -1;
    }
    if (Char_IsOutOfGame(p, 0)) {
        return -1;
    }
    if (p->status & 8) {
        return -1;
    }
    if (Char2_IsInMotion41(p)) {
        return -1;
    }
    if (p->motionKind == 10) {
        return -1;
    }
    return 1;
}

/* How far to turn at once towards something at distance base: half of angle, less factor times a fifth of the distance
   (kept between 10 and 1000), at least 1.
   Both games. */
s16 Enemy_GetTurnRate(f32 base, f32 factor, s16 angle) {
    s16 counter;

    base /= 10.0f;
    if (base < 1.0f) {
        base = 1.0f;
    }
    if (base > 100.0f) {
        base = 100.0f;
    }
    counter = (s16)(2.0f * base * -factor);
    counter += angle / 2;
    if (counter <= 0) {
        counter = 1;
    }
    return counter;
}
