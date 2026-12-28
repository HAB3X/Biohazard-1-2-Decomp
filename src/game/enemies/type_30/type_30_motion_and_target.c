/* BOTH GAMES | game > enemies > type 30 > type_30_motion_and_target.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose; not proven yet): starting its animations,
   choosing what to do about its target, starting a new step, and working out jumps and falls.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "flight_decls.h"
#include "enums/act_type_30.h"


/* Functions from other files. */
s32 Npc_MayInteractWith(Thing *t, void *p, u32 range, s32 a, f32 far);
void Enemy30_PickRandomStep(Thing *t);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);   /* > 0: the motion has ended */
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);
void choose_approach_or_contact_step(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/type_30_switch_motion_f2.c. */
/* Start an animation for enemy type 30. While it moves (action 1) the change blends over 10 frames, except from
    animations 7, 0xC and 0xF; in an attack (action 2) only from animation 8. 10 frames is a third of a second. When it
   is already playing that animation, it just moves on a frame.
   Runs as most of its steps begin. In: t, the enemy; motion, the animation's number. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 has its own, in type_30_switch_motion_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void switch_motion_with_action_blend(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur != 7 && cur != 0xC && cur != 0xF) {
                blend = 10.0f;
            }
        } else if (t->act[0] == TYPE_30_ACT_ATTACK) {
            if (cur == 8) {
                blend = 10.0f;
            }
        }
        Enemy_StartMotion(t, motion, 0.0f, blend);
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Choose what enemy type 30 does about its target, then start that step.

    No target: nothing changes.
    Its interest in the target is under 250: it does something at random.
    It notices the target within 300 game units: it attacks (action 2).
     The target is more than 300 game units away: it walks at it (step 5, Enemy30_ApproachStep, 2 times in 16) or runs
    at it weaving from side to side (step 6, Enemy30_ChaseTurn, 14 in 16).
    Else it stands and waits (step 4), or turns to the target (step 7) when the target is more than 0x800 (about 11
    degrees) off to either side.
   Runs when a wait runs out, from many of its steps; you see it pick what to do next. In: t, the enemy. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void choose_approach_or_contact_step(Thing *t) {
    s8 next = 0;
    void *p = t->target;
    u16 r;

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0]; /* remember the old action and step */
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        Enemy30_PickRandomStep(t);
        return;
    }
    /* Does it notice the target? Npc_MayInteractWith asks Enemy_Notices: the target must be within 300 game units and
       inside a view 0x3FFC wide (about a quarter of the way round; 0x10000 is all round). The 0xB is not read. */
    if (Npc_MayInteractWith(t, p, 0x3FFC, 0xB, 300.0f)) {
        next = 4;
    } else if (!(t->targetDist <= 300.0f)) {
        next = 1;
    }
    switch (next) {
    case 1:
        r = random_number(1);
        t->act[0] = 1;
        if ((s16)(r & 0xF) < 2) {
            t->act[1] = 5;
        } else {
            t->act[1] = 6;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 4:
        t->act[0] = TYPE_30_ACT_ATTACK;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    default:
        t->act[0] = 1;
        if (t->targetAngle < -0x800 || t->targetAngle > 0x800) {
            t->act[1] = 7;
        } else {
            t->act[1] = 4;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
    Enemy30_SetStepTimers(t); /* the new step's wait */
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Start action `act` at step `step`: remember the old pair (prevAct), set the new step's wait and tell the other
   players' machines.

    Runs from the enemy's steps, when one ends. In: t, the enemy; act and step. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy30_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Start a jump or a fall. v is the upward speed to start with (game units a frame), h how far below where it is now
   the fall ends, and gravity takes 2 game units a frame off the speed each frame (gFrameStep, 2 in play). The answer,
   how many frames it takes, goes in timer1.
   Runs as a fall or a leap starts, from set_flight_rate and the fall steps. In: t, the enemy; h; v. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void init_vertical_flight_frames(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    FIELD(t, f32, VER(0xD04, 0xD1C)) = v; /* the upward speed: velocity.y, at 0xD04 in File 1, 0xD1C in File 2 */
    t->unkD0 = step; /* the pull of gravity each frame (unkD0 is accel[1]) */
    /* How many frames until it is h below where it started: it rises while its speed lasts and comes back down,
       faster each frame. The school formula for that (v plus the square root of v squared plus twice gravity times
       h, all over gravity) gives the count. */
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* After a fall, choose how it gets up or dies, by its health. From step 0 (lying): alive, get up (step 1); dead,
   step 2 (Enemy30_FallWithEffectsStep, falling one way). From step 4 (fallen down): alive, get up (step 5); dead,
   step 6 (Enemy30_FallOtherWayStep, falling the other way).
   Runs when a fall animation ends. In: t, the enemy. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Enemy30_GetUpOrDie(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            set_action_and_step_keeping_previous(t, 4, 2);
        } else if (t->act[1] == 4) {
            set_action_and_step_keeping_previous(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            set_action_and_step_keeping_previous(t, 4, 1);
        } else if (t->act[1] == 4) {
            set_action_and_step_keeping_previous(t, 4, 5);
        }
    }
}

/* After a flinch: when it has no health left or is worn down (its knock-down count, which builds up with each hit,
   has reached 1000), it falls down (action 4, step 4) if alive, or dies (step 7). Else it chooses what to do about its
   target.

   Runs when the flinch ends (Enemy30_PlayHurtMotion). In: t, the enemy. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void select_action_4_by_hp_or_knockdown(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0; /* no health left */
        }
        if (t->hp > 0) {
            set_action_and_step_keeping_previous(t, 4, 4);
        } else {
            set_action_and_step_keeping_previous(t, 4, 7);
        }
    } else {
        choose_approach_or_contact_step(t);
    }
}

/* Start a leap that rises and comes back down to the height it left from. First it works out n: how many whole frames
   the leap takes to climb, from the height h, the speed v and gravity (2 game units a frame, gFrameStep). Then the
   upward speed is set to n times gravity, so it climbs for exactly n frames and falls for n more.

   Runs as a leap starts, from Enemy30_LeapAtTarget. In: t, the enemy; h; v. Out: 2 times n, the frames the whole leap
   takes.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
f32 derive_ballistic_duration_and_step(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;
    f32 n = (s32)((-v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step);

    t->unkD0 = step;
    FIELD(t, f32, VER(0xD04, 0xD1C)) = n * step;
    return 2.0f * n;
}
