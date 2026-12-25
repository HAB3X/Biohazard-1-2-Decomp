/* BOTH GAMES | game > enemies > licker > licker_choose_and_start.c */
/* Licker (type 0): choosing its next action (Licker_ChooseNextAction), starting an action
   (Licker_ChangeAction) or a motion
   (Licker_SetMotion), picking an idle step, and the
   stages that leave and take up its resting crouch.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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
#include "game_enemies_licker_decls.h"
#include "enums/act_licker.h"

s8 Licker_PickResponseAction(Thing *t);

s32 Licker_StartEventAction(Thing *t);
void Licker_PickIdleStep(Thing *t);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
void Licker_ChooseNextAction(Thing *t);

/* Picks the next action toward its target when a step has finished, unless (File 1 only) scenario 2 wants it
   elsewhere. It idles when the target interests it too little, leaves or takes up its resting motions first, and
   turns first (step 4) when a target within 130 is behind it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_ChooseNextAction(Thing *t) {
#ifndef VERSION_F2
    if (Licker_StartEventAction(t)) {
        return;
    }
#endif
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        Licker_PickIdleStep(t);
        return;
    }
    if (Licker_PickResponseAction(t) < 0) {
        return;
    }
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && t->act[1] != 2 && t->act[1] != VER(13, 10) &&
        (t->motion == 4 || t->motion == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == LICKER_ACT_RUN_ATTACK_ACTION && (t->act[1] == 1 || t->act[1] == 2) && t->motion != 4 &&
               t->motion != 5) {
        t->act[2] = 12;
    } else if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION) {
        if (t->targetDist < 130.0f && (t->targetAngle < -0x4000 || t->targetAngle > 0x4000)) {
            t->act[3] = t->act[1];
            t->act[1] = 4;
        }
    }
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Starts an action at a step: remembers the old action, clears act[2] and act[3], sets the step's timers and tells
   the others.
   Name: from a community label, not checked against the game.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ChangeAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Starts a motion from a frame, blending -6 into motions 0x15 to 0x17 and 10 frames in action 1 (not from a few
   motions); a motion that is playing already plays on.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_SetMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (motion == 0x15 || motion == 0x16 || motion == 0x17) {
            blend = -6.0f;
        } else if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && cur != 8 && cur != 9 && cur != 0xE && cur != 0xF &&
                   cur != 0x10 && cur != 0x11 && cur != 0x26 && cur != 0x13) {
            blend = 10.0f;
        }
        Enemy_StartMotion(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

#ifdef VERSION_F2
void Licker_SetMotionF2(Thing *t, s32 motion,
                                                                                     f32 start);
#endif
/* Each game has its own function that starts a licker's motion. */
#define START_MOTION VER(Licker_SetMotion, \
                         Licker_SetMotionF2)

/* Stages 10 to 13 of act[2] that several steps share: motion 0x15 leaves the resting crouch, and motion 0x16 (0x17
   on the ceiling) takes it up again, then the step itself starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_LeaveRestingPoseStep(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++; /* on to the next piece */
        START_MOTION(t, 0x15, 0.0f);
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 12:
        t->act[2]++; /* on to the next piece */
        switch (t->posture) {
        case 0:
            START_MOTION(t, 0x16, 0.0f);
            break;
        case 1:
            START_MOTION(t, 0x16, 0.0f);
            break;
        case 2:
            START_MOTION(t, 0x17, 0.0f);
            break;
        }
        break;
    case 13:
        if (t->layers[0].frame == 22.0f) {
            t->act[2] = 0;
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_hidden_and_react_f2.c. */
/* Starts an idle step of action 1: from the plain idle it picks at random one of four idle steps (0 to 3), leaving
   its resting crouch first, then sets the step's timers and tells the others.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_hidden_and_react_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_PickIdleStep(Thing *t) {
    if (Licker_StartEventAction(t)) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && t->act[1] == 0) {
        switch (random_number(1) & 7) {
        case 0:
        case 1:
        case 2:
            t->nextStep = 1;
            break;
        case 3:
            t->nextStep = 2;
            break;
        case 4:
        case 5:
            t->nextStep = 3;
            break;
        default:
            t->nextStep = 0;
            break;
        }
    } else {
        t->nextStep = 0;
    }
    t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
    t->act[1] = t->nextStep;
    if (t->motion == 4 || t->motion == 5) {
        t->act[2] = 10;
    }
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Clears the numbers the look-around step keeps between frames.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_ClearLookHistory(Actor *t) {
    FIELD(t, s16, VER(0xD3A, 0xD52)) = FIELD(t, s16, VER(0xD3C, 0xD54)) = FIELD(t, s16, VER(0xD3E, 0xD56)) =
        FIELD(t, s16, VER(0xD40, 0xD58)) = FIELD(t, s16, VER(0xD36, 0xD4E)) = FIELD(t, s16, VER(0xD38, 0xD50)) =
            FIELD(t, u8, VER(0xD33, 0xD4B)) = 0;
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Goes on after a hit. Without health, or when the knock-down is 1000, it goes down (action 4, step 4); after
   motion 0x21 it crouches (action 1, step 13); else it picks its next action.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_start_and_recoil_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_AfterHitStep(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0; /* no health left */
        }
        Licker_ChangeAction(t, 4, 4);
    } else if (t->motion == 0x21) {
        Licker_ChangeAction(t, 1, 0xD);
    } else {
        Licker_ChooseNextAction(t);
    }
}
