/* BOTH GAMES | game > enemies > type 30 > enemy30_glide_shrink_and_turn.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose): its slide to a pose another player sent, its
   shrinking away when dead, its return from hiding, how it picks its next step, and its swinging turn.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "gamedecl.h"
#include "giant_spider_decls.h"
#include "game_enemies_type_30_file_types.h"
#include "game_enemies_type_30_decls.h"

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void set_action_and_step_keeping_previous(Thing *t, s32 a, s32 b);
void switch_motion_with_action_blend(Thing *t, s32 a);

void Enemy30_SetStepTimers(Thing *t);


/* Hands back the number it is given. Enemy30_SwingTurn passes its heading through it as it works out where to turn.
   Code note: passing the heading through it makes the rebuilt program read the heading after the direction, as the
   original does; the game plays the same. Only File 1's Enemy30_SwingTurn uses it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IdS32(s32 v) {
    return v;
}

/* Action 1, step 8 (online): the enemy slides over 20 frames (two thirds of a second) to the place and heading another
   player's machine sent (see saved_pose_checks.c), walking (animation 3) or, more than 200 game units away, running
   (4). Then it takes up the action, step and timers sent with it.

   Runs every frame it is in that step; you see it glide into place. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.
        piece 0  split the whole move and turn into 20 equal steps and start the walk
        piece 1  each frame: one step and one turn; after the last, put it exactly in place and take up the saved action

   How the games differ: File 2's copy is Enemy30_GlideToSentPoseF2 (enemy30_actions_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_GlideToSentPose(Thing *t) {

    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->slideTime = 0x14; /* 20 frames */
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->slideRun != 0) {
            switch_motion_with_action_blend(t, 4);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            switch_motion_with_action_blend(t, 3);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] = t->rot[1] + t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}

/* Action 4, step 3: the dead enemy shrinks into the floor over one second (its height scale runs down to 0), then goes
   into hiding (action 5). Nothing can hit it, and players' aim and partners skip it.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
        piece 0  no health; a one-second count (timer1, with its start kept in timer3)
        piece 1  shrink; when the count ends, action 5
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_ShrinkAway(Thing *t) {
    s16 frames;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        frames = 60 / gFrameStep;
        t->timer3 = frames;
        t->timer1 = frames;
        break;
    case 1:
        if (--t->timer1 <= 0) {
            set_action_and_step_keeping_previous(t, 5, 0);
        } else {
            t->scale[1] = (f32)t->timer1 / (f32)t->timer3;
        }
        break;
    }
}

/* Action 4, step 7: as Enemy30_ShrinkAway, but its health is left as it is.

   When the game runs it: once a frame in that step. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_ShrinkAwayKeepHealth(Thing *t) {
    s16 frames;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        frames = 60 / gFrameStep;
        t->timer3 = frames;
        t->timer1 = frames;
        break;
    case 1:
        if (--t->timer1 <= 0) {
            set_action_and_step_keeping_previous(t, 5, 0);
        } else {
            t->scale[1] = (f32)t->timer1 / (f32)t->timer3;
        }
        break;
    }
}

/* Action 5: the enemy waits hidden, without health, to come back.

   What the player sees: nothing while it waits; then it reappears and goes for someone, or stands.
   When the game runs it: once a frame in action 5 (only while it has a target). In: t, the enemy. Out: nothing.
        step 0  hide it, forget every target, clear "entered" and its hidden step, and tell the other players (message
                0x32: an enemy's hidden step changed)
        step 1  wait until something sets "entered" again (the byte at 0xC2B in File 1, 0xC48 in File 2; see
                Type30Flight in flight.c)
        step 2  when timer1 runs out: with a target that holds 250 interest or more and lacks status mark 0x2000000
                (which state that is has not been checked), jump at it and latch on (action 2, step 2); else stand
                (action 1, step 0)
   Every frame (with a target): not put on the floor, not moved by its animation, nothing can hit it, and the 0x301
   enemy marks are on (players' aim and partners skip it; the 0x100 mark's use is not known yet).
   Name: worked out from what it does.

   How the games differ: File 2 uses Enemy30_ComeBackF2 (enemy30_actions_f2.c) in its place.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_ComeBack(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->noFloor = 1; /* it is not put on the floor */
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->enemyFlags |= 0x301;
        switch (t->act[1]) {
        case 0:
            t->act[1]++;
            t->visible = 0; /* not drawn */
            t->hp = 0; /* no health left */
            Enemy_ForgetTargets(t);
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            break;
        case 1:
            if (FIELD(t, u8, VER(0xC2B, 0xC48)) != 0) {
                t->act[1]++;
            }
            break;
        case 2:
            if (--t->timer1 < 0) {
                if (Enemy_PickTarget(t, 0xFA) != 0 && target != NULL && !(target->status & 0x2000000)) {
                    set_action_and_step_keeping_previous(t, 2, 2);
                } else {
                    set_action_and_step_keeping_previous(t, 1, 0);
                }
            }
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/enemy30_actions_f2.c. */
/* Picks the enemy's next step of action 1 (moving about) and starts it, keeping the old action and step (prevAct).
   After step 2 it is step 1 or 3, at random; after any other, one of four from D_0023AB38, at random. Then it starts
   the step's timers and tells the other players.

   When the game runs it: when a step of action 1 ends. In: t, the enemy. Out: nothing.

    Runs when a step of action 1 ends (Enemy30_Idle, Enemy30_IdleTwoPart, Enemy30_Roam,
   choose_approach_or_contact_step).
   Name: worked out from what it does.

   How the games differ: File 2's copy is in enemy30_actions_f2.c; File 1's keeps the pick in nextStep first. Only
   File 1 builds this function: the VERSION_F2 lines are File 2's form of the same body, kept beside it, but File 2
   uses its own copy.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_PickRandomStep(Thing *t) {
    Bytes4 steps = D_0023AB38;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
#ifdef VERSION_F2
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] == 2) {
        if (random_number(1) & 1) {
            t->act[1] = 1;
        } else {
            t->act[1] = 3;
        }
    } else {
        t->act[1] = steps.v[random_number(1) & 3];
    }
    Enemy30_SetStepTimers(t);
#else
    if (t->act[1] == 2) {
        if (random_number(1) & 1) {
            t->nextStep = 1;
        } else {
            t->nextStep = 3;
        }
    } else {
        t->nextStep = steps.v[random_number(1) & 3];
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy30_SetStepTimers(t);
#endif
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/enemy30_actions_f2.c. */
/* Turns the enemy towards a direction, swinging from side to side as it goes (a weaving walk).

   In: o, the enemy; yaw, the direction to turn to, measured from its heading; limit, how fast it may turn (it turns at
   most limit / 120, times gFrameStep, less 1, a frame). Out: nothing.
    Every two seconds (120 sixtieths) the swing changes side; the swing so far is added to the direction.
   Called by Enemy30_ChaseTurn and Enemy30_Roam; you see it weave as it runs.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in enemy30_actions_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_SwingTurn(DrawObjFull *o, s32 yaw, s32 limit) {
    Enemy *e = (Enemy *)o; /* the same enemy: timer2 counts to the next swing, spin[1] is the swing so far, bit 0
                               of unkC37, its lowest on/off mark, which side it swings to */
    s16 step;
    s16 target;
    s32 count;

    step = (s16)limit / 120 * gFrameStep - 1;
    count = e->timer2 - 1;
    e->timer2 = count;
    if ((s16)count < 0) {
        e->unkC37 ^= 1;
        e->timer2 = 120 / gFrameStep;
    }
    /* Code note: IdS32 makes the rebuilt program read the heading after the direction, as the original does; the
       game plays the same. */
    target = (s16)yaw + IdS32(o->rot[1]);
    e->spin[1] += (e->unkC37 & 1) ? step : -step;
    o->rot[1] += S16_ClampAbs(target + e->spin[1] - o->rot[1], step);
}
