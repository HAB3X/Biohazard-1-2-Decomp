/* FILE 1 ONLY | game > enemies > gamma hunter > gamma_hunter_get_up_f1.c */
/* Gamma hunter (type 23), File 1: the steps of action 4 that collapse, lie down again and get up (steps 1 to 4, 6
   and 7).
   File 2's twins of the get-up steps are in gamma_hunter_get_up_f2.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"


void Enemy_ForgetTargets(Thing *t);

/* Action 4, step 1: the gamma hunter gets up with its first get-up motion (0x2E), first turned half round when it lay
   in its first lying motion (0x2C). If it had no health it is refilled. Its set's restart timer is turned off (0xFF),
   its knock-down count reset and its set no longer marked down or dead. After animation frame 80 it tilts back to level
   as it stands; when the motion ends it chooses its next action.
   Runs every frame it is in action 4, step 1; you see it rise.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_GetUpTurnedStep(Thing *t) {
    s32 r = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0x2C) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2E, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            r = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, r);
}

/* Action 4, step 2: the gamma hunter collapses dead (motion 0x2D, health 0), first turned half round when it fell in
   motion 0x25 or 0x2A so it lies the way it fell, then lies there (action 4, step 0).
   Runs every frame it is in action 4, step 2, after a killing blow on land; you see it slump.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_CollapseStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        if (t->motion == 0x25 || t->motion == 0x2A) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2D, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 0);
        }
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Action 4, step 3: the gamma hunter lies in its second lying motion (0x2F) until its wait ends, then gets up (action
   4, step 4).
   A negative wait marks it dead: its health goes to 0, its set's reaction timer starts (Enemy_StartReactionTimer) and
   it waits instead until the set's timer is off (0xFF, when the set's restart delay has run out); then it gets up
   again.
   Piece 5 starts its lying motion again: GammaHunter_Init starts it there when the hunter enters the room already down
   or dead.
   Runs every frame it is in action 4, step 3; you see it lie still.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_LieDownAgainStep(Thing *t) {
    s16 n;

    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x2F, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            Enemy_StartReactionTimer(t);
            t->act[2] = 2;
            t->hp = 0; /* no health left */
        }
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            GammaHunter_StartAction(t, 4, 4);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            GammaHunter_StartAction(t, 4, 4);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 2;
        GammaHunter_PlayMotion(t, 0x2F, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Action 4, step 4: the gamma hunter gets up with its second get-up motion (0x31). If it had no health it is refilled.
   Its set's restart timer is turned off (0xFF), its knock-down count reset and its set no longer marked down or dead.
   After animation frame 80 it tilts back to level; when the motion ends it chooses its next action.
   Runs every frame it is in action 4, step 4; you see it rise.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_GetUpStep(Thing *t) {
    s32 r = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x31, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            r = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, r);
}

/* Action 4, step 6: the gamma hunter lies in its third lying motion (0x32), first turned half round when it fell in
   motion 0x28, until its wait ends, then gets up (action 4, step 7).
   A negative wait marks it dead: its health goes to 0, its set's reaction timer starts and it waits until the set's
   timer is off (0xFF); then it gets up again.
   Piece 5 starts its lying motion again: GammaHunter_Init starts it there when the hunter enters the room already down
   or dead.
   Runs every frame it is in action 4, step 6; you see it lie still.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_LieDownLastStep(Thing *t) {
    s16 n;

    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0x28) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x32, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            Enemy_StartReactionTimer(t);
            t->act[2] = 2;
            t->hp = 0; /* no health left */
        }
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            GammaHunter_StartAction(t, 4, 7);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            GammaHunter_StartAction(t, 4, 7);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 2;
        GammaHunter_PlayMotion(t, 0x32, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Action 4, step 7: the gamma hunter gets up with the last of its three get-up motions (0x34). If it had no health it
   is refilled. Its set's restart timer is turned off (0xFF), its knock-down count reset and its set no longer marked
   down or dead. When the motion ends it chooses its next action.
   Runs every frame it is in action 4, step 7; you see it rise.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_GetUpLastStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x34, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}
