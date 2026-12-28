/* BOTH GAMES | game > enemies > targeting > targeting_angles.c */
/* Enemies choosing a target: directions between enemies and players, turn rates, and small helpers.

   Games: Both games.
   Versions: Japanese. */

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


s32 Enemy_GetAngleFromPlayer(Actor *t, s8 p);
void get_angles_between_characters(DrawObjFull *o, DrawObjFull *p, s16 *ang);

/* Puts an enemy on this frame's list of things that can be hit (register_hit_entry: list 2, the hittable things;
   kind 7, an enemy), unless this frame's movement flags have mark 4 (nothing can hit it). Every enemy's update calls
   it once a frame (Dog_Update, AlphaHunter_Update, Neptune_Update and others), so your shots can find it.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Enemy_AddToHittableList(Thing *t) {
    if (!(t->moveFlags & 4)) {
        register_hit_entry(t, 2, 7);
        return;
    }
}

/* Returns a random short wait from one row of the wait table D_006F7700 (in 60ths of a second), divided by gFrameStep
   (at least 1). Thanatos's attack choice uses it (Thanatos_PickAttack).

   In: row, which eight waits to pick from. Code note: the random number is cut to a two-byte number before the table
   is read, as the original does (match: the random number is masked into a u16 before the table is read, and the
   division is on its own line).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s16 Enemy_PickRandomWait(u8 row) {
    u16 r = random_number(1) & 7;
    s16 v = D_006F7700[row][r];

    v /= gFrameStep;
    if (v == 0) {
        v = 1;
    }
    return v;
}

/* Works out one frame's turn from one angle toward another.

   When it runs: each time an enemy that is turning toward a place looks again where the place is
   (Enemy_TurnTowardPos); the player sees the enemy turn at a steady rate, then settle.
   In: from, the angle now; to, the angle wanted; limit, the most to turn in one frame (angles count 0x10000 to a full
   turn). Out: limit (with the right sign) while more than that is left; 1 or -1 once less is left; 0 when the angles
   are equal.
   Code note (match): the difference is kept twice, once as a 16-bit value for its size and once as a whole number
   for its sign, and limit comes in as a whole number that is narrowed where it is used; that gives the original's
   code.
   Name: worked out from what it does.
   How the games differ: File 2 has its own copy with another name (targeting_f2.c).
   Games: File 1 only.
   Versions: Japanese. */
s32 Angle_TurnStepToward(s16 from, s16 to, s32 limit) {
    s16 size = to - from; /* how far apart, made positive below */
    s32 sign = size;      /* the same, kept for its sign */

    if (size == 0) {
        return 0;
    }
    size = (size < 0) ? (s16)-size : size;
    /* Less than one full step left: turn by the smallest amount. */
    if ((s32)size < (s16)limit) {
        if (!(sign < 0)) {
            return 1;
        }
        return -1;
    }
    /* Otherwise a full step, toward the wanted angle. */
    if (sign < 0) {
        limit = (s16)-limit;
    }
    return limit;
}

/* Turns a direction by three angles (0x10000 a full turn each). Neptune_LungeAndBite uses it to place the shark 400
   game units from its target.

   In: ang, the angles; v, the direction. Out: out, the turned direction.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Vec_RotateByAngles(Angles16 ang, f32 *v, f32 *out) {
    Vec3 in;
    f32 res[3];
    Mat44 m;

    in = *(Vec3 *)v;
    Mtx_SetAngles(ang.x, ang.y, ang.z, &m);
    flvecApplyMat33(res, (f32 *)&in, (f32 *)&m);
    *(Vec3 *)out = *(Vec3 *)res;
}

/* Returns where a player is, seen from an enemy: the direction to the player, counted from a quarter turn before the
   way the enemy faces. Under half a turn (0x8000): the player is in front of it. The moth's and the G mutant's hit
   answers use it (Moth_TakeHit, GMutant_TakeHit).

   In: o, the enemy; t, the player. The direction comes from the game's table of who is where (worked out once a frame).
   Code note: Enemy_GetAngleFromPlayer is declared as giving a full-size number here, so its answer is cut as the
   original cuts it (match: Enemy_GetAngleFromPlayer is declared s32 here, as the original masks its result with
   andi).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
u16 Enemy_BearingToPlayer(DrawObjFull *o, u8 *t) {
    return (s16)(u16)Enemy_GetAngleFromPlayer(&o->actor, (s8)t[3]) - (o->rot[1] - 0x4000);
}

/* The same answer as Enemy_BearingToPlayer, but measured afresh from the two places instead of read from the table.
   GMutant_TakeHit uses it.
   Name: worked out from what it does (first given by a fan's label list; an early name, still in lower case).

   Games: Both games.
   Versions: Japanese. */
u16 return_geometric_target_bearing_relative(DrawObjFull *o, DrawObjFull *t) {
    s16 ang[3];

    get_angles_between_characters(o, t, ang);
    return ang[1] - (o->rot[1] - 0x4000);
}

/* Returns where a player is, seen from an enemy, counted from an eighth of a turn before the way the enemy faces. Its
   answer divided into four quarters (the answer's top two binary digits, answer >> 14) gives the side the player is
   on: 0 front, 1 one side, 2 behind, 3 the other side. The caterpillar's and Neptune's hit answers use it to tell
   which side a hit came from.
   Name: worked out from what it does (first given by a fan's label list; an early name, still in lower case).

   Games: File 1 only.
   Versions: Japanese. */
u16 return_cached_target_bearing_relative(DrawObjFull *o, u8 *t) {
    s16 a = Enemy_GetAngleFromPlayer(&o->actor, (s8)t[3]);
    s16 b = o->rot[1] - 0x2000;
    return (s16)(a - b);
}

/* Starts the plain hit effect (kind 1) at a place, turned by three angles. The zombies' bite effect uses it
   (Zombie_ShowBiteEffect). The 0 in its name is the first number it passes (Effect_SpawnContactByKind's slot 0), not
   the kind.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Effect_StartContactEffect0(f32 *pos, s16 *angles) {
    Mat44 m;

    flmatInit((f32 *)&m);
    Mtx_SetAngles(angles[0], angles[1], angles[2], &m);
    Effect_SpawnContactByKind(0, &m, pos, 1);
}

/* Shows nothing: the entry for hit kind 0 in the table of hit effects.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy_NoHitEffect(Thing *t, u8 enemyType) {
}

/* Tells whether an enemy may pick a player as its target.

   In: a, the enemy; idx, the player's number. Out: 1 when it may; -1 when not. Not when the player is in another room,
   out of the game, has status mark 8 (one of the two "dying" marks), or is playing animation 0x41 (which animation
   that is, not known yet) or motion kind 10.
   When the game runs it: as an enemy picks a player (Enemy_PickBestPlayer) and as Thanatos looks for a new target.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Works out how fast an enemy may turn toward something, from how far away it is: the nearer, the faster.

   In: base, the distance; factor, how much distance slows the turn; angle, twice the fastest turn. Out: the turn rate,
   at least 1. The distance is divided by 10 and kept between 1 and 100; the rate is half of "angle" less twice that
   number times the factor. The turning code asks it (Enemy_TurnTowardPos, step_actor_heading_to_point).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
