/* BOTH GAMES | game > enemies > type 30 > enemy30_chase_and_roam.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose; see type_30_motion_and_target.c): roaming,
   chasing its target in swinging turns, and standing still.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"
#include "shared_decls.h"
#include "gamedecl.h"
#include "regis_licker.h"
#include "game_enemies_type_30_decls.h"

/* Functions from other files. */
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Enemy30_PickRandomStep(Thing *t);
void switch_motion_with_action_blend(Thing *t, s32 motion);
void Enemy30_SwingTurn(Thing *t, s16 yaw, s32 limit);

/* Action 1, step 6: the enemy runs at its target (animation 4), weaving from side to side as it goes, until its wait
   runs out or it is within 150 game units. Then it chooses again.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_ChaseTurn(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 4);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        /* Unless it was already chasing: start the weave afresh on the side in act[3] (kept in the lowest mark of
           unkC37). The first change of side comes after one second (60 sixtieths); after that Enemy30_SwingTurn
           changes side every 2 seconds. */
        if (t->prevAct[1] != 6) {
            t->turnStep = 0;
            t->timer2 = 60 / gFrameStep;
            t->unkC37 = t->act[3];
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_approach_or_contact_step(t);
        } else {
            if (t->targetDist < 150.0f) {
                choose_approach_or_contact_step(t);
            } else {
                /* weave towards the target; 0x638E (about 140 degrees) gives Enemy30_SwingTurn a turn of about 2
                   degrees a frame */
                Enemy30_SwingTurn(t, t->targetAngle, 0x638E);
            }
        }
        /* at 1.2 times normal speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, kOnePointTwo); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 4: the enemy stands (animation 0) until its wait runs out, then chooses again. Coming from getting up
   (action 4, step 1), it is first moved 17 game units to its side so it stands where the getting-up animation left it.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_StandAndWait(Thing *t) {
    Vec3 offset;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->prevAct[0] == 4 && t->prevAct[1] == 1) {
            /* The offset (gEnemy30ChaseOffset: 17 game units to its side) turned to its heading; angles run 0 to
               65535 for a full turn, and kTwoPi turns that into the turn tool's units (two pi, about 6.28, to a full
               turn). Last frame's position moves too, so it does not look like a step. */
            offset = gEnemy30ChaseOffset;
            flvecRotY((f32 *)&offset, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
            Vec3_Add(t->pos, t->pos, (f32 *)&offset);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_approach_or_contact_step(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 3: the enemy roams (animation 3), weaving round a random direction, until its wait runs out; then it
   does something else at random. If it finds a target first, it chooses what to do about it.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Enemy30_Roam(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(t, 3);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        /* Unless it was already roaming: start the weave afresh on a random side (the lowest mark of unkC37). */
        if (t->prevAct[1] != 3) {
            t->turnStep = 0;
            t->timer2 = 60 / gFrameStep;
            t->unkC37 = random_number(1) & 1;
        }
        /* the direction it roams: a random -15 to 16 angle units off its heading; with 0x10000 to a full turn that
           is almost straight ahead */
        t->act[3] = (random_number(1) & 0x1F) - 0xF;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Enemy30_PickRandomStep(t);
        } else {
            /* weave; 0x2AAB (60 degrees) gives Enemy30_SwingTurn a turn of about 1 degree a frame */
            Enemy30_SwingTurn(t, t->act[3], 0x2AAB);
            if (Enemy_PickTarget(t, 0xFA)) {
                choose_approach_or_contact_step(t);
            }
        }
        /* at 1.2 times normal speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, kOnePointTwo); /* move the animation on by one frame */
        break;
    }
}
