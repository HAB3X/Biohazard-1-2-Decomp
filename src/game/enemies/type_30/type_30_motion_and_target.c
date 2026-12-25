/* BOTH GAMES | game > enemies > type 30 > type_30_motion_and_target.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose; see type_30_motion_and_target.c): starting its
   animations, choosing what to do about its target, starting a new step, and working out jumps and falls.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);   /* > 0: the motion has ended */
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);
void choose_approach_or_contact_step(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/type_30/type_30_switch_motion_f2.c. */
/* Start an animation for enemy type 30. While it moves (action 1) the change blends over 10 frames, except from
   animations 7, 0xC and 0xF; in an attack (action 2) only from animation 8. When it is already playing that animation,
   it just moves on a frame.

   When the game runs it: as most steps begin. In: t, the enemy; motion, the animation's number. Out: nothing.

   Name: from a community label, not checked against the game.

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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Choose what enemy type 30 does about its target, then start that step.

    No target: nothing changes.
    Its interest in the target is under 250: it does something at random.
    It notices the target within 300 game units: it attacks (action 2).
    The target is more than 300 away: it walks (step 5, 2 times in 16) or roams after it (step 6, 14 in 16).
    Else it stands and waits (step 4), or turns to the target (step 7) when the target is more than 0x800 (about 11
    degrees) off to either side.

   When the game runs it: when a wait runs out, from many steps. In: t, the enemy. Out: nothing.
   Name: from a community label, not checked against the game.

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
    /* does it notice the target? (Enemy_Notices weighs 0x3FFC and 0xB; what each is, is not known yet) */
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

   When the game runs it: from the enemy's steps, when one ends. In: t, the enemy; act and step. Out: nothing.
   Name: from a community label, not checked against the game.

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

/* Start a jump or a fall. v is the upward speed to start with, h the height it ends below where it is now, and gravity
   takes gFrameStep off the speed each frame. The answer, how many frames it takes, goes in timer1.

   When the game runs it: as a fall or a leap starts. In: t, the enemy; h; v. Out: nothing.
   Name: from a community label, not checked against the game.

   Games: Both games.
   Versions: Japanese. */
void init_vertical_flight_frames(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    FIELD(t, f32, VER(0xD04, 0xD1C)) = v; /* the upward speed */
    t->unkD0 = step; /* the pull of gravity each frame */
    /* frames until it is h below: (v + the square root of v squared + 2 g h) / g */
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* After a fall, choose how it gets up or dies, by its health. From step 0 (lying): alive, get up (step 1); dead, step
   2. From step 4 (fallen down): alive, get up (step 5); dead, step 6.

   When the game runs it: when a fall animation ends. In: t, the enemy. Out: nothing.
   Name: from a community label, not checked against the game.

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

/* After a flinch: when it has no health left or is worn down (knockDown 1000 or more), it falls down (action 4, step 4)
   if alive, or dies (step 7). Else it chooses what to do about its target.

   When the game runs it: when the flinch ends. In: t, the enemy. Out: nothing.
   Name: from a community label, not checked against the game.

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

/* Start a jump that goes up and comes down to the same height. n is the whole number of frames it rises, from the
   height h, the speed v and gravity (gFrameStep a frame); the upward speed is n times gravity.

   When the game runs it: as a leap starts. In: t, the enemy; h; v. Out: 2 times n, the frames the whole jump takes.
   Name: from a community label, not checked against the game.

   Games: Both games.
   Versions: Japanese. */
f32 derive_ballistic_duration_and_step(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;
    f32 n = (s32)((-v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step);

    t->unkD0 = step;
    FIELD(t, f32, VER(0xD04, 0xD1C)) = n * step;
    return 2.0f * n;
}
