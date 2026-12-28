/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_choose_action.c */
/* The tentacle tip (enemy type 55): choosing its next action and step, starting animations, and starting a fall.

    When the game runs them: as the tentacle tip's steps begin or end. The game runs at 30 frames a second. Where the
   code divides a number by gFrameStep (2 in play), that number is in sixtieths of a second. Distances are game units.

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
extern u8 gFrameStep;           /* sixtieths of a second in one game frame: 2 in play (30 a second), 1 at 60 */

s32 Npc_MayInteractWith(Thing *t, void *p, u32 range, s32 a, f32 far);
void Enemy_StartRandomAction1Step(Thing *t);
void TentacleTip_SetStepTimers(Thing *t);
s32 Enemy_PickTarget(Thing *t, s32 a);

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/fall_stand_and_motion_steps_f2.c. */
/* Start an animation for the tentacle tip. A new animation starts at frame `start`; while it moves (action 1) the
   change blends over 10 frames (a third of a second). When it is already playing that animation, it just moves on a
   frame. "Variant" in the name: it keeps the animation it has when that is the one asked for, else picks the new one.

   Runs as most of its steps begin. In: t, the tentacle tip; motion, the animation's number; start, the first frame.
   Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Choose what the tentacle tip does about its target, then start that step.

    No target: nothing changes.
     Its interest in the target is under 250 (interest builds up to 0x1FFF, 8191, as it sees and hears someone): it
    idles (action 1, steps 0 to 2).
    It notices the target and their heights differ by less than 200 game units: it attacks (action 2).
    The target is more than 100 game units away: chosen at random, it waits (step 3, 2 times in 16), crawls (step 4,
    7 in 16) or crawls the faster way (step 5, 7 in 16).
    Else it waits (step 3), or turns to the target (step 6) when the target is more than 0x800 (about 11 degrees) off
    to either side.

   Runs when a wait runs out, from many of its steps; you see it pick what to do next. In: t, the tentacle tip. Out:
   nothing.
   Name: worked out from what it does (first given by a fan's label list).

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
    /* Does it notice the target? Npc_MayInteractWith asks Enemy_Notices: the target must be within 100 game units and
       inside a view 0x3FFC wide (about a quarter of the way round; 0x10000 is all round). The 4 is not read. */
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

    Runs from the tentacle tip's steps, when one ends. In: t, the tentacle tip; act and step. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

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

    Runs when the tentacle tip has nothing better to do (TentacleTip_ChooseAction, the end of a drop or climb); you
   see it idle. In: t, the enemy. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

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

/* Start a jump or a fall. v is the upward speed to start with (game units a frame), h how far below where it is now
   the fall ends, and gravity takes 2 game units a frame off the speed each frame (gFrameStep, 2 in play). The answer,
   how many frames it takes, goes in timer1.

   Runs as a fall or a leap starts, from the throw, drop and leap steps. In: t, the tentacle tip; h; v. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_StartJumpOrFall(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    FIELD(t, f32, VER(0xD04, 0xD1C)) = v; /* the upward speed: fallVel[1], at 0xD04 in File 1, 0xD1C in File 2 */
    t->unkD0 = step; /* the pull of gravity each frame (unkD0 is accel[1], which the fall steps read) */
    /* How many frames until it is h below where it started: it rises while its speed lasts and comes back down,
       faster each frame. The school formula for that (v plus the square root of v squared plus twice gravity times
       h, all over gravity) gives the count. */
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c. */
/* Look for a target: first one whose interest is 250 (0xFA) or more, then the nearest player in danger. The second
   look runs last, so when it finds a player, that player is the target, whatever the first look chose.

   Runs every frame in the steps where it has a target, from TentacleTip_RunMoveAction. In: t, the tentacle tip. Out:
   1 when it has a target, 0 when not.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 has its own, in enter_steps_and_enemy_frames_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
u8 TentacleTip_PickTarget(Thing *t) {
    u8 a = Enemy_PickTarget(t, 0xFA);
    u8 b = TentacleTip_PickNearestPlayer(t);

    return a || b;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/enter_steps_and_enemy_frames_f2.c. */
/* Start the tentacle tip's resting animation: the dead pose (animation 0xB from frame 50, a pose part way in) while
   it is dying, else the standing one (animation 0) from its start.

   Runs as it is set up (TentacleTip_Init). In: t, the tentacle tip. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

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
