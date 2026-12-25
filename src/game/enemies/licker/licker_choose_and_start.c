/* BOTH GAMES | game > enemies > licker > licker_choose_and_start.c */
/* Licker (type 0): choosing its next action (Licker_ChooseNextAction), starting an action
   (Licker_ChangeAction) or a motion
   (Licker_SetMotion), picking an idle step, and the
   stages that leave and take up its resting crouch.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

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

/* Picks the licker's next action toward its target when a step has finished.
   File 1 first lets an event take it over (Licker_StartEventAction: in scenario 2, Hellfire, room 0x23, event flags
   0x85 to 0x87 send it to walk to a goal, action 1, step 18). It idles when the target holds too little of its interest
   (under 250 of 8191), else it asks Licker_PickResponseAction. Before the chosen step: when it is crouching (motion 4
   or 5) it leaves the crouch first (piece 10), when it attacks with a reach or pounce (attack steps 1 and 2) without
   crouching it takes up the crouch first (piece 12); a move toward a target within 130 game units and more than a
   quarter turn to the side turns first (step 4, keeping the chosen step in act[3]). Then it sets the step's timers and
   sends its state online.
   Called whenever one of its steps ends; you see it decide to chase, attack or crouch.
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

/* Starts an action at a step: remembers the old action, clears the step's piece and variant (act[2] and act[3]), sets
   the step's timers and sends its state online.
   Called by many licker steps when they move it on.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: this file is built for both games, but only File 1 uses this copy: File 2's own
   (Licker_StartActionSavingOld) is still in assembly, and its steps call that one.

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

/* Starts one of the licker's motions (animations) from a start frame. Into its crouch-leaving and crouch-taking motions
   (0x15, 0x16, 0x17) it uses blend -6 (a negative number is the game's other blend form; what it changes is not known
   yet); in action 1 the old motion fades into the new over 10 animation frames, except after its corner and fall
   motions (8, 9, 0xE to 0x11, 0x13, 0x26). A motion that is playing already plays on.
   Called by every licker step that changes its motion.
   Name: worked out from what it does.

   How the games differ: this file is built for both games, but only File 1 uses this copy: File 2's own
   (Licker_SetMotionF2) is still in assembly.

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

/* Pieces 10 to 13 that several steps share, for its resting crouch: 10 starts the motion that leaves the crouch (0x15)
   and 11 waits for it to end; 12 starts the motion that takes up the crouch (0x16, or 0x17 on the ceiling) and 13 waits
   for animation frame 22 of it, where the crouch is reached. Then the step itself starts (piece 0).
   Called by the licker's idle, side-step, turn and walk steps when they are in those pieces (Licker_ChooseNextAction
   and Licker_PickIdleStep send them there); you see it rise from or sink into its crouch.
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
/* Starts an idle step of action 1. After its plain idle (step 0) it picks at random: walk its route (step 1) 3 times in
   8, look around (step 2) 1 in 8, spin on the spot (step 3) 2 in 8, idle again (step 0) 2 in 8; after any other step it
   idles. It leaves its resting crouch first (piece 10) when it was crouching, then sets the step's timers and sends its
   state online.
   First, File 1 lets an event take it over (Licker_StartEventAction: in scenario 2, Hellfire, room 0x23, event flags
   0x85 to 0x87 send it to walk to a goal).
   Called when an idle or wait runs out, or the target holds too little interest.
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

/* Clears the numbers the look-around step (action 1, step 2) keeps between frames: six 16-bit numbers and one byte of
   the licker's record (at 0xD33 to 0xD41 in File 1, 0xD4B to 0xD59 in File 2; what each holds is not named yet), so a
   new look starts afresh.
   Called by Licker_LookAroundStep when a look starts; you see it look about from the start again.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_ClearLookHistory(Actor *t) {
    FIELD(t, s16, VER(0xD3A, 0xD52)) = FIELD(t, s16, VER(0xD3C, 0xD54)) = FIELD(t, s16, VER(0xD3E, 0xD56)) =
        FIELD(t, s16, VER(0xD40, 0xD58)) = FIELD(t, s16, VER(0xD36, 0xD4E)) = FIELD(t, s16, VER(0xD38, 0xD50)) =
            FIELD(t, u8, VER(0xD33, 0xD4B)) = 0;
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Goes on after a flinch or recoil. With no health left, or once it has taken enough hits to be knocked down (its
   knock-down count at 1000 or more), it goes down (action 4, step 4); after its big flinch (motion 0x21) it crouches
   and waits (action 1, step 13); else it picks its next action.
   Called by Licker_Flinch and Licker_RecoilStep when their motion ends.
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
