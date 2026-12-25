/* BOTH GAMES | game > enemies > g mutant > g_mutant_choose_next.c */
/* The G mutant (enemy type 29): choosing its next action, keeping two animation layers together, and the test whether
   this machine may move it.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "g_mutant.h"
#include "giant_spider_f1_decls.h"

/* Its normal shadow, hit spheres and bumping sphere (hit_shapes.c), put back after a move that changed them. */
extern void *D_0023ACCC[];
extern void *D_0023ACD0[];
extern Vec4f **D_006F4CF4[];


/* The G mutant chooses its next action. First it is put back to normal: not worn down, its attack does not hurt
   (contact mark 1 on), its normal shadow and hit shapes, normal collisions. Then: while it still holds on to a target
   (its hold time is not 0) it follows (action 5); else it forgets the players and takes the next move of its pattern
   (action 1).

   When the game runs it: when a move ends. In: t, the G mutant. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GMutant_ChooseNext(Thing *t) {
    t->prevAct[0] = t->act[0]; /* remember the old action and step */
    t->prevAct[1] = t->act[1];
    t->knockDown = 0;
    t->contactFlags |= 1;
    t->shadowDef = D_0023ACCC[0];
    t->hitShape = D_0023ACD0[0];
    t->postureQuat = **D_006F4CF4[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->collMask = 0x20FFFF; /* what it bumps into (0x20FFFF), and what its attack hurts (nothing) */
    t->collMask2 = 0;
    FIELD(t, u8, VER(0xD2B, 0xD43)) = 0; /* its "seen" mark (seenFlag in g_mutant_actions.h) is cleared */
    if (t->targetHoldFrames != 0) {
        GMutant_StartFollowPattern(t);
        return;
    }
    Enemy_ForgetTargets(t);
    FIELD(t, u8, VER(0xD24, 0xD3C)) = 6; /* its pattern cursor (patCol) to 6, as at set-up */
    GMutant_StartNextPatternStep(t);
    FIELD(t, s16, VER(0xD12, 0xD2A)) = 1; /* its cue timer (cueTicks) to 1, as at set-up */
}

/* Keeps the G mutant's second animation layer on the same animation as the first. When the second has ended, it is
   started on the animation it is given (motion) at the first layer's frame, so the two move together.

   When the game runs it: while it walks or chases along its route. In: t; motion. Out: 1 when the two agree (or were
   just brought together); 0 while the second layer is still playing its own animation to the end.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 GMutant_SyncSecondTrack(Thing *t, s32 motion) {
    if ((u16)t->layers[0].motion == (u16)t->layers[1].motion) {
        return 1;
    }
    if (!(t->layers[1].frame < t->motionTracks[1].endFrame)) {
        GMutant_SetMotion(t, motion, 0, t->layers[0].frame, 10.0f);
        return 1;
    }
    return 0;
}

/* Tells whether this machine may move the G mutant now: nothing waits to be sent to the other players' machines, and,
   online, this machine runs the room it is in.

   When the game runs it: while it walks its route (GMutant_WalkAlongRoute). In: t, the G mutant. Out: 1 yes, 0 no.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 GMutant_CanAct(Thing *t) {
    s32 who;

    if ((u8)t->tellOthers != 0) {
        return 0;
    }
    if (is_session_submode_1_or_2() == 1) {
        who = get_first_room_owner(t->room);
        if (gGame.playerNo != who) {
            return 0;
        }
    }
    return 1;
}
