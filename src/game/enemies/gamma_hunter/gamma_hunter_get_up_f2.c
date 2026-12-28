// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_get_up_f2.c */
/* Gamma hunter (type 23), File 2: the steps that get it up after it was lying down.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "gamma_hunter.h"
#include "actor_steps_f2.h"

void GammaHunter_ChooseAction(Thing *t);


/* Action 4, step 3: the gamma hunter lies in its second lying motion (0x2F) until its wait ends, then gets up (action
   4, step 4). It forgets its targets, and players and partners do not aim at it.
   Piece 5 starts its lying motion again: the hunter's set-up starts it there when it enters the room already down.
   Runs every frame it is in action 4, step 3; you see it lie still.
   Name: File 1's name for the same step. File 1's also has a wait for a dead hunter, which lies there until its
   enemy set may restart it; File 2's has not.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_LieDownAgainStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x2F, 0.0f);
        Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_StartAction(t, 4, 4);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        GammaHunter_PlayMotion(t, 0x2F, 0.0f);
        Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Action 4, step 4: the gamma hunter gets up with its second get-up motion (0x31). If it had no health it is refilled
   and the other players' machines are told (message 8, online). Its set's restart timer is turned off (0xFF), its
   knock-down count reset and its set no longer marked down or dead. After animation frame 80 it tilts back to level;
   when the motion ends it chooses its next action.
   Runs every frame it is in action 4, step 4; you see it rise.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_GetUpStep(Thing *t) {
    s32 next = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x31, 0.0f);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            Enemy_SendChangedMessage(t, 8);
        }
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            next = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, next);
}

/* Action 4, step 1: the gamma hunter gets up with its first get-up motion (0x2E), first turned half round when it lay
   in its first lying motion (0x2C). If it had no health it is refilled and the other players' machines are told
   (message 8). Its set's restart timer is turned off (0xFF), its knock-down count reset and its set no longer marked
   down or dead. After animation frame 80 it tilts back to level; when the motion ends it chooses its next action.
   Runs every frame it is in action 4, step 1; you see it rise.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_GetUpTurnedStep(Thing *t) {
    s32 next = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0x2C) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2E, 0.0f);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            Enemy_SendChangedMessage(t, 8);
        }
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            next = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, next);
}

/* Action 4, step 6: the gamma hunter lies in its third lying motion (0x32), first turned half round when it fell in
   motion 0x28, until its wait ends, then gets up (action 4, step 7). It forgets its targets, and players and partners
   do not aim at it.
   Piece 5 starts its lying motion again: the hunter's set-up starts it there when it enters the room already down.
   Runs every frame it is in action 4, step 6; you see it lie still.
   Name: File 1's name for the same step. File 1's also has a wait for a dead hunter, which lies there until its
   enemy set may restart it; File 2's has not.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_LieDownLastStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0x28) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x32, 0.0f);
        Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_StartAction(t, 4, 7);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        GammaHunter_PlayMotion(t, 0x32, 0.0f);
        Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
        break;
    }
}
