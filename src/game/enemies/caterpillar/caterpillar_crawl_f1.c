/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_crawl_f1.c */
/* The giant caterpillar (enemy type 10), File 1: timing its motions, checking the pose another player's machine
   sent, and crawling along its route.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "enemy.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"
#include "caterpillar.h"
#include "game_enemies_caterpillar_decls.h"

s8 Actor_AdvanceMotionTracks(void *o, f32 speed);   /* a DrawObjFull or a Thing */

void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

/* Moves the caterpillar's animation on by one frame and answers whether the motion is over. Motion 3 counts as over
   when its timer (timer1) runs out, not when the animation ends.

   When the game runs it: each frame of a motion chain (Caterpillar_PlayMotionChain). In: o, the caterpillar. Out:
   1 when the motion is over, else 0.

   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Caterpillar_StepMotionAndWait(DrawObjFull *o) {
    s16 n;

    if (o->unk1F2 == 3) { /* the motion it is playing (kept at 0x1F2) is 3 */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        n = o->timer1 - 1;
        o->timer1 = n;
        return n <= 0;
    }
    return (u8)Actor_AdvanceMotionTracks(o, 1.0f);
}

/* The caterpillar's check before it glides to the pose another player's machine sent (online). The pose counts when
   its action is 1 (moving about) or 5 (crawl at the target) and its place is under 500 away.

   In: o, the caterpillar. Out: 1 when it can glide there, else 0. It also keeps the line to the place (toTarget), how
   far it must turn (turnError), and whether the place is more than 200 game units away (farBand). The distances are
   game units. The game's enemy message handler (online) asks it when a pose arrives.
   Code note: this function sees the caterpillar's record through its own view (SavedTargetThing), whose names for
   the sent pose differ from the enemy record's: its savedPos is the enemy's slideEnd.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Caterpillar_IsNearSavedTarget(DrawObjFull *o) {
    SavedTargetThing *v = (SavedTargetThing *)o;
    f32 dist;

    if (test_byte_is_one_or_five(o) != 0) {
        Vec3_Sub(v->toTarget, v->savedPos, o->pos);
        dist = flvecCalcLength(v->toTarget);
        v->turnError = v->savedYaw - o->rot[1];
        if (dist >= 500.0f) {
            return 0;
        }
        if (dist <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}

/* The function takes (t, motion, start, blend); this declaration adds an unused number after motion. Written this
   way so it rebuilds the original exactly: each call then passes a 0 in that place, as the original does. */
void Caterpillar_SetMotion(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);

/* Action 1, step 2: the caterpillar crawls along its route (motion 4) toward its goal for 4 to 10 seconds (from a
   small table of times in the game's data, D_0023A8D0), and stops when it gets within 30 game units of its target.
   Then it picks what to do next.

   When the game runs it: every frame of the step. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Caterpillar_CrawlAlongRoute(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        /* First frame: the next route point toward its goal (none: pick another move), a timer of 4, 6, 8 or 10
           seconds, and tell the other players (message 0x3B: place, heading, timer, action, step, route point and
           interest). */
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        if (t->nextNode == -1) {
            Caterpillar_ChooseNext(t);
            return;
        }
        t->timer1 = D_0023A8D0[random_number(1) & 3];
        t->timer1 /= gFrameStep;
        t->tellOthers = 0x3B;
        /* runs straight on into piece 0 */
    case 0:
        /* Start the crawl motion, unless it is playing already. */
        t->act[2] = 1;
        if (D_006D644C[0] != t->motionTracks[0].motion) {
            Caterpillar_SetMotion(t, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        /* Crawl. Within 30 of the target, stop now if the motion just ended, else let it play out (piece 2). */
        /* D_0023BE6C: a word of the game's data used here only to keep the answer "the motion ended" for a moment. */
        D_0023BE6C = Actor_AdvanceMotionTracks(t, 1.0f);
        if (t->targetDist <= 30.0f) {
            if (D_0023BE6C != 0) {
                Caterpillar_ChooseNext(t);
                return;
            }
            t->act[2]++; /* on to the next piece */
        }
        /* Turn toward the goal: as in Caterpillar_CrawlToTarget (20 degrees when the goal was out of view, else 150
           degrees). */
        if (t->targetHidden != 0) {
            t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                        t, (SeePos *)t->goalPos, t->turnSpeed, 0xE38, 0);
        } else {
            t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                                        t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, t->unkC84);
        }
        break;
    case 2:
        /* When the crawl motion ends, pick the next move. */
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Caterpillar_ChooseNext(t);
        }
        break;
    }
}
