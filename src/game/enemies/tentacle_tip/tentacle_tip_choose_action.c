/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_choose_action.c */
/* The tentacle tip (enemy type 55): choosing its next action and step, starting animations, and starting a fall.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_tentacle_tip_decls.h"
#include "enums/act_tentacle_tip.h"

/* Data and functions from other files. */
extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */

s32 Npc_MayInteractWith(Thing *t, void *p, u32 range, s32 a, f32 far);
void Enemy_StartRandomAction1Step(Thing *t);
void TentacleTip_SetStepTimers(Thing *t);
s32 Enemy_PickTarget(Thing *t, s32 a);

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/fall_stand_and_motion_steps_f2.c. */
/* Start an animation for the tentacle tip. A new animation starts at frame `start`; while it moves (action 1) the
   change blends over 10 frames. When it is already playing that animation, it just moves on a frame.

   When the game runs it: as most steps begin. In: t, the tentacle tip; motion, the animation's number; start, the first
   frame. Out: nothing.

   Name: from a community label, not checked against the game.

   How the games differ: File 2 has its own, in fall_stand_and_motion_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            blend = 10.0f;
        }
        Enemy_StartMotion(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Choose what the tentacle tip does about its target, then start that step.

    No target: nothing changes.
    Its interest in the target is under 250: it idles (action 1, steps 0 to 2).
    It notices the target and their heights differ by less than 200: it attacks (action 2).
    The target is more than 100 away: it crawls, chosen at random: wait (step 3, 2 times in 16), crawl (step 4, 7 in
    16) or crawl the faster way (step 5, 7 in 16).
    Else it waits (step 3), or turns to the target (step 6) when the target is more than 0x800 (about 11 degrees) off
    to either side.

   When the game runs it: when a wait runs out, from many steps. In: t, the tentacle tip. Out: nothing.
   Name: from a community label, not checked against the game.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_ChooseAction(Thing *t) {
    s8 next = 0;
    Thing *p = t->target;
    u16 r;
    s16 k;

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0]; /* remember the old action and step */
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        Enemy_StartRandomAction1Step(t);
        return;
    }
    /* does it notice the target? (Enemy_Notices weighs 0x3FFC, 4 and 100; what each is, is not known yet) */
    if (Npc_MayInteractWith(t, p, 0x3FFC, 4, 100.0f)) {
        if (flAbs(p->pos[1] - t->pos[1]) < 200.0f) {
            next = 4;
        }
    } else if (!(t->targetDist <= 100.0f)) {
        next = 1;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    switch (next) {
    case 1:
        r = random_number(1);
        t->act[0] = 1;
        k = r & 0xF;
        if (k < 2) {
            t->act[1] = 3;
        } else if (k < 9) {
            t->act[1] = 4;
        } else {
            t->act[1] = 5;
        }
        break;
    case 4:
        t->act[0] = TENTACLE_TIP_ACT_RUN_ATTACK_ACTION;
        t->act[1] = 0;
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    /* Instead of waiting, turn; act[3] keeps the step to come back to. */
    if (t->act[0] == 1 && t->act[1] == 3 && (t->targetAngle < -0x800 || t->targetAngle > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 6;
    }
    TentacleTip_SetStepTimers(t); /* the new step's wait */
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Start action `act` at step `step`: remember the old pair (prevAct), set the new step's wait and tell the other
   players' machines.

   When the game runs it: from the tentacle tip's steps, when one ends. In: t, the tentacle tip; act and step.
   Out: nothing.
   Name: from a community label, not checked against the game.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    TentacleTip_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* The enemy idles: it starts action 1 at a random step, 0 to 2, and tells the others.

   When the game runs it: when an enemy has nothing better to do. In: t, the enemy. Out: nothing.

   Name: from a community label, not checked against the game.

   How the games differ: File 2 has its own, in not_sorted_yet_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_StartRandomAction1Step(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->nextStep = random_number(1) % 3;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    TentacleTip_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Start a jump or a fall. v is the upward speed to start with, h the height it ends below where it is now, and gravity
   takes gFrameStep off the speed each frame. The answer, how many frames it takes, goes in timer1.

   When the game runs it: as a fall or a leap starts. In: t, the tentacle tip; h; v. Out: nothing.
   Name: from a community label, not checked against the game.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_StartJumpOrFall(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    FIELD(t, f32, VER(0xD04, 0xD1C)) = v; /* the upward speed (fallVel[1]) */
    t->unkD0 = step; /* the pull of gravity each frame */
    /* frames until it is h below: (v + the square root of v squared + 2 g h) / g */
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c. */
/* Look for a target: one whose interest is 250 or more, then the nearest player in danger, who comes first.

   When the game runs it: once a frame in the steps where it has a target. In: t, the tentacle tip. Out: 1 when it has a
   target, 0 when not.

   Name: from a community label, not checked against the game.

   How the games differ: File 2 has its own, in enter_steps_and_enemy_frames_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
u8 TentacleTip_PickTarget(Thing *t) {
    u8 a = Enemy_PickTarget(t, 0xFA);
    u8 b = TentacleTip_PickNearestPlayer(t);

    return a || b;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c. */
/* Start the tentacle tip's resting animation: the dead pose (animation 0xB from frame 50) while it is dying, else the
   standing one (animation 0) from its start.

   When the game runs it: as it is set up (TentacleTip_Init), and from a crow step. In: t, the tentacle tip. Out:
   nothing.

   Name: from a community label, not checked against the game.

   How the games differ: File 2 has its own, in enter_steps_and_enemy_frames_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void TentacleTip_StartBaseMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotion(t, 0xB, 50.0f, 0.0f);
    } else {
        Enemy_StartMotion(t, 0, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}
