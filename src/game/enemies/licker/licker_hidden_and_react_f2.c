// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_hidden_and_react_f2.c */
/* Licker (type 0), File 2: waiting hidden for its enemy set's signal, picking an idle step and reacting to a target.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "enemy_ai.h"
#include "giant_spider_decls.h"
#include "enums/act_licker.h"



void Licker_SetMotionF2(Thing *o, s32 motion, f32 start);

/* Action 5 (hidden), step 4: a licker that waits out of sight for a signal. It runs every frame the licker is in this
   step. It stays hidden until the room's script releases its enemy set (the group of enemies it was placed with), then
   you see it for params[5] seconds (a number set by the room) in motion 6, its shown pose. Then it hides for good
   (hidden step 5) and, online, tells the other players so.
   Pieces (act[2], the part of the step it is in): 0 hide it; 1 wait for the release; 2 show it and count down;
   3 stay hidden.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_HiddenSignalStep(Thing *t) {
    s32 left;

    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->posture = 0; /* lined up as on the floor */
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Licker_SetMotionF2(t, 6, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            t->timer1 = t->params[5] * 60 / gFrameStep; /* params[5] seconds: 60ths of a second, halved by gFrameStep
                                                           (2 in normal play), counted down once a frame */
        }
        break;
    case 2:
        left = t->timer1 - 1;
        t->timer1 = left;
        if ((s16)left < 0) {
            t->act[2]++; /* on to the next piece */
            FIELD(t, u8, 0xC48) = 6; /* the same in a byte of its own (0xC48; use not known yet) */
            gEnemySets[t->set].hiddenStep = 6; /* its set records hidden step 5 (stored as step + 1) */
            Enemy_SendChangedMessage(t, 0x32); /* online: message 0x32 sends its hidden step to the others */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 3:
        t->visible = 0; /* not drawn */
        break;
    }
}

/* Starts one of the licker's idle steps of action 1 (moving about). It runs when the licker has nothing worth chasing:
   after a step ends or when its target interests it too little. You see it stand, walk its route, look round or turn
   on the spot. Steps by chance, out of 8: walk the route (step 1) 3; look around (step 2) 1; spin on the spot (step 3)
   2; the plain idle (step 0) 2. A licker that is not in action 1, step 0 takes the plain idle.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_PickIdleStep(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && t->act[1] == 0) {
        switch (random_number(1) & 7) {
        case 0:
        case 1:
        case 2:
            t->act[1] = 1;
            break;
        case 3:
            t->act[1] = 2;
            break;
        case 4:
        case 5:
            t->act[1] = 3;
            break;
        default:
            t->act[1] = 0;
            break;
        }
    } else {
        t->act[1] = 0;
    }
    /* In its resting crouch (motions 4 and 5) it first stands up: piece 10 (Licker_LeaveRestingPoseStep). */
    if (t->motion == 4 || t->motion == 5) {
        t->act[2] = 10;
    }
    Licker_SetStepTimers(t); /* how long the step lasts */
    t->tellOthers = 7; /* online: message 7 sends its actions, timers, place and the wall it is on */
}

/* The licker picks its next move toward its target. Its idle steps (stand, walk the route, look round, spin) call it;
   you see it start a chase, an attack or a turn. A target that interests it little (interest below 250; interest is a
   score that builds while it senses you, 4000 is strong) sends it back to idling. A chase or close move toward a
   target more than 0x800 (about 11 degrees; 0x10000 is a full turn) to either side starts with a turn to face it
   (step 4); the planned step waits in act[3].
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_ReactToTarget(Thing *t) {
    s8 pick;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[t->targetIsNpc][t->targetIndex] < 250) {
        Licker_PickIdleStep(t);
        return;
    }
    pick = Licker_PickResponseAction(t);
    if (pick < 0) {
        return;
    }
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && (pick == 1 || pick == 3) &&
        (t->targetAngle < -0x800 || t->targetAngle > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 4;
    }
    /* From its resting crouch (motions 4 and 5) a move other than look around (2) or crouch and wait (10) first
       stands it up (piece 10); a reach or pounce attack (attack steps 1 and 2) from any other pose first crouches it
       (piece 12). Both pieces are Licker_LeaveRestingPoseStep's. */
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && t->act[1] != 2 && t->act[1] != 10 &&
        (t->motion == 4 || t->motion == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == LICKER_ACT_RUN_ATTACK_ACTION && (t->act[1] == 1 || t->act[1] == 2) && t->motion != 4 &&
               t->motion != 5) {
        t->act[2] = 12;
    }
    Licker_SetStepTimers(t); /* how long the step lasts */
    t->tellOthers = 7; /* online: message 7 sends its actions, timers, place and the wall it is on */
}
