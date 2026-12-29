/* FILE 2 ONLY | game > enemies > licker > licker_revive_and_surfaces_f2.c */
/* Licker (type 0), File 2: getting up with its health back (Licker_ReviveStep, Licker_ReviveOtherSideStep), starting
   an action, and lining its body up with its surface when it is moved online.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play (N / gFrameStep is N 60ths of a second). Distances are game units. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "giant_spider_decls.h"
#include "game_enemies_licker_decls.h"
#include "enums/act_licker.h"

/* The licker's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD18];
    f32 normal[3];           /* 0xD18: the normal of the surface it holds on to */
    u8 padD0C[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to that surface */
} Licker;


void Licker_SetMotionF2(Thing *t, s32 motion,
                                                                                     f32 start);

void Licker_ChooseNextAction(Thing *t);

/* Action 4 (down), step 1: the licker gets back up after lying on the floor (step 3). It runs every frame of the
   step; you see it rise (its getting-up motion, 0x2A), then go on to its next move. Nothing can hit it meanwhile. As
   it starts it is made whole again: full health if it had none, its knock-down count back to 0, the get-up timer of
   its enemy set stopped, and its set no longer marked dead. */
void Licker_ReviveStep(Thing *t) {
    t->moveFlags |= 4; /* for this frame: nobody pushes it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(t, 0x2A, 0.0f);
        gEnemySetTimer[t->set] = 0xFF; /* its set's get-up timer off (0xFF) */
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 4 (down), step 5: as Licker_ReviveStep, for a licker lying on its other side (step 7): you see it rise in
   its other getting-up motion (0x2E). */
void Licker_ReviveOtherSideStep(Thing *t) {
    t->moveFlags |= 4; /* for this frame: nobody pushes it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(t, 0x2E, 0.0f);
        gEnemySetTimer[t->set] = 0xFF; /* its set's get-up timer off (0xFF) */
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_ChooseNextAction(t);
        }
        break;
    }
}

/* Starts the licker on a new action and step (File 2's Licker_ChangeAction). Its hurt, down and fade-out steps call
   it when they hand over to the next one. It remembers the old action and step, starts the new step at its first
   piece (act[2] and act[3], the piece and the step's variant, back to 0), sets how long the step lasts and, online,
   tells the other players.
   Name: from a fan's label list. */
void Licker_StartActionSavingOld(Thing *t, u8 act, u8 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Licker_SetStepTimers(t);
    t->tellOthers = 7; /* online: message 7 sends its actions, timers, place and the wall it is on */
}

/* Lines the licker up with the floor, wall or ceiling it holds on to and moves it for this frame, so you see it cling
   flat to the surface. Enemy_ApplyTiltAndMoveByType runs it for lickers. Its tilt is a turn (a quaternion, four
   numbers for a rotation) from straight up to the surface's out direction, by its posture. */
void Licker_ApplyTiltAndMove(Thing *t) {
    Licker *licker = (Licker *)t;

    /* While it changes surface (action 1, step 12): the place in its drawing table (matrix: the numbers that place
       and turn it on screen; slots 12 to 14 hold the place) is its new place first. */
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && t->act[1] == 12) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    Quat_AlignToAxis(licker->tilt, licker->normal, t->posture);
    Licker_BuildMatrixAndMove(t);
}
