/* FILE 2 ONLY | game > enemies > targeting > step_actor_heading_to_point_f2.c */
/* Enemy steering, File 2: turning toward a point now and then.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "item.h"
#include "talkcond.h"
#include "enemy.h"
#include "g_mutant_actions.h"
extern f32 D_2492C0;
s16 Enemy_GetTurnRate(s16 base, f32 scale, f32 offset);
s32 Enemy_GetTurnStep(s16 cur, s16 target, s16 step);
s32 Enemy_IsPointInHeadingRange(ActorD *a, f32 *to, u32 range);

/* Works out how far an enemy should turn this frame to head for a point. It only looks every few frames.

   What the player sees: the enemy corrects its course in small turns, not every frame.
   In: a, the enemy; target, the point; modifier, a base for the turn rate; range, how wide "ahead" is; delay, frames
   between looks (counted once a frame: 30 a second); turnStep, the heading it turns from (its present heading: the
   name is old). Out: the turn for this frame; 0 on frames where it does not look.
   Who calls it: not found in the decompiled code yet.
   Name: worked out from what it does (an early name, still in lower case).

   Games: File 2 only.
   Versions: Japanese. */
s32 step_actor_heading_to_point(ActorD *a, f32 *target, s16 modifier, u32 range, s8 delay, s16 turnStep) {
    Vec3 dest;
    s16 ang[4];
    s16 count;
    f32 dist;
    f32 dx;
    f32 dz;

    dest = *(Vec3 *)target;
    /* The point is outside the wedge "range" wide (an angle; 0x10000 a full turn) around the room's heading 0
       (Enemy_IsPointInHeadingRange does not use the enemy's own heading; the byte unkC9F notes the answer: 1 outside),
       or the enemy is against a wall: look this very frame. */
    a->unkC9F = 0;
    if (Enemy_IsPointInHeadingRange(a, &dest.x, range & 0xFFFF) == 0) {
        a->unkC9F = 1;
        a->timer3 = 1;
    }
    if (a->wallFlags != 0) {
        a->timer3 = 1;
    }
    /* Time to look: measure the distance on the flat, set the wait before the next look, and get the turn rate for that
       distance and the heading to the point (kept in unkBF4). */
    if (--a->timer3 <= 0) {
        dx = dest.x - a->pos[0];
        dz = dest.z - a->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        a->timer3 = delay;
        count = Enemy_GetTurnRate(modifier, dist, D_2492C0); /* D_2492C0: a stored distance the rate is worked from */
        Geom_PitchAndHeadingTo(ang, a->pos, &dest.x);
        a->unkBF4 = ang[1]; /* unkBF4: the heading to the point (the enemy's targetAngle place) */
        return Enemy_GetTurnStep(turnStep, a->unkBF4, count);
    }
    return 0;
}
