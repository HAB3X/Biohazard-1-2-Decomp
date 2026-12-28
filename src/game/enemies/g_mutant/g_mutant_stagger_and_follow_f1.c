/* FILE 1 ONLY | game > enemies > g mutant > g_mutant_stagger_and_follow_f1.c */
/* The G mutant (enemy type 29), File 1: staggering from hits, one of its deaths, following its target, and the test
   whether it glides to a place another machine sent.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "vu0.h"
#include "g_mutant.h"
#include "actor_steps_f2.h"
#include "caterpillar.h"
#include "g_mutant_health.h"
#include "game_enemies_g_mutant_decls.h"
#include "game_enemies_types.h"

/* Data and functions from other files, and two bytes of the G mutant that the shared types do not name yet: 0xD2B, set
   while its target is hidden; 0xCCA, near or far for a glide. */
extern DrawObjFull *gGMutantAttacker;
extern Row60S D_0071A04C[];
void set_flag28_only_for_scenario23(s32 on);
extern Thing *gGMutantTarget;
u8 Enemy_IsPlayerHidden(Thing *t, s8 kind);
typedef struct {
    u8 pad0[0xD2B];
    u8 seen;
} SeenView;
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);

typedef struct {
    u8 pad[0xCCA];
    s8 unkCCA;
} StaggerProbeView;
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

/* Action 3, step 4: the G mutant is held back by hits. It plays one of eight stagger animations, taken in turn from the
   list for the side it was hit on, until its wait (its third timer) is over; then it recovers (animation 0x15 or 0x16,
   by the side) and chooses its next action. You see it stagger back.

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_Stagger(Thing *t) {
    s32 mot;

    switch (t->act[2]) {
    case 0xFF:
        FIELD(t, u8, 0xD27)++; /* the next of the eight (its stagger count, motionCycle, runs 0 to 7) */
        FIELD(t, u8, 0xD27) &= 7;
        t->tellOthers = 0x11; /* message 0x11 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        /* Piece 0: who hit it, the hit's effect, every layer back to the first animation set, and the stagger animation
           for the side (its hit side, hitSide: 1 one side, else the other). */
        gGMutantAttacker = Enemy_FindAttacker(t);
        t->partner = gGMutantAttacker;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        if (FIELD(t, u8, 0xD1A) == 1) {
            mot = D_0023ACE8[FIELD(t, u8, 0xD27)];
        } else {
            mot = D_0023ACF0[FIELD(t, u8, 0xD27)];
        }
        GMutant_SetMotion(t, mot, 0, 0.0f, 0.0f);
        break;
    case 1:
        /* the animation's answer is kept in a shared value (D_0023BF2C; what reads it is not known yet) */
        D_0023BF2C = Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
            mot = 0x16;
            if (FIELD(t, u8, 0xD1A) == 1) {
                mot = 0x15;
            }
            GMutant_SetMotion(t, mot, 0, 0.0f, 7.0f);
        }
        break;
    default:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GMutant_ChooseNext(t);
        }
        break;
    }
}

/* Action 4, step 1: the G mutant dies. As GMutant_DeathSequence (actions_f1.c), but with the one death animation 0x13.

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_Die(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x46; /* message 0x46 to the other players' machines */
    /* falls through into step 0 */
    case 0:
        GMutant_RunHitEffect(t);
        Player_CountHit(gGMutantAttacker);
        set_flag28_only_for_scenario23(1); /* event flag 28, only in scenario 0x23 */
        t->act[2] = 1;
        t->hasGoal = 0;
        t->hp = -1;
        D_0071A04C[t->set].v = -1; /* health gone in its enemy set too */
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        GMutant_SetMotion(t, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 5, following: where it walks to, then the step it is in. When it can see its target, it walks straight at them
   (its goal takes the target's place). While the target is hidden from it, it goes from route point to route point
   towards them: it takes the next point when within 40 game units of the last one, or after 600 frames (20 seconds).

   When the game runs it: once a frame while it follows someone (action 5); you see it come after you. In: t, the G
   mutant. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_FollowTarget(Thing *t) {
    SeenView *sv = (SeenView *)t;

    if (t->target != NULL) {
        if (Enemy_IsPlayerHidden(t, gGMutantTarget->kind)) {
            if (sv->seen != 0) {
                if (--t->timer2 <= 0) {
                    t->targetDist = 0.0f;
                }
            } else {
                t->targetDist = 0.0f;
            }
            if (t->targetDist <= 40.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, gGMutantTarget->pos, t->pos);
                t->timer2 = 600;
            }
            sv->seen = 1;
            D_006E0570[t->act[1]](t);
            return;
        }
        sv->seen = 0;
        FIELD(t, f32, 0xC44) = gGMutantTarget->pos[0]; /* its goal takes the target's place (across and along) */
        FIELD(t, f32, 0xC4C) = gGMutantTarget->pos[2];
    }
    D_006E0570[t->act[1]](t);
}

/* Tells whether the G mutant should glide to the place another machine sent: yes when the place is less than 500 game
   units away (it also notes whether the place is far, more than 200 units, which picks the glide's animation). But the
   first test, GMutant_GlideTestReturnsZero, always says no, so in File 1 it never glides and the rest never runs.

   When the game runs it: not known yet (no caller in the C code so far). In: t, the G mutant. Out: 1 glide, 0 not.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 GMutant_CanGlideToSentPose(Thing *t) {
    f32 len;

    if (GMutant_GlideTestReturnsZero() != 0) {
        Vec3_Sub(t->slideStep, t->slideEnd, t->pos);
        len = flvecCalcLength(t->slideStep);
        t->slideTurn = t->slideHeading - t->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            ((StaggerProbeView *)t)->unkCCA = 0;
        } else {
            ((StaggerProbeView *)t)->unkCCA = 1;
        }
        return 1;
    }
    return 0;
}
