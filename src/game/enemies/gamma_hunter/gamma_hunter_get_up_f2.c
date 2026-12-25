// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_get_up_f2.c */
/* Gamma hunter (type 23), File 2: the steps that get it up after it was lying down.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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


/* Action 4, step 3: lies on the ground (motion 0x2F) until its wait ends, then gets up through action 4, step 4;
   piece 5 starts the motion again.
   Games: File 2 only.
   Versions: Japanese. */
void func_005817F0(Thing *t) {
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        GammaHunter_PlayMotion(t, 0x2F, 0.0f);
        Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Gets up with the get-up motion, refilling its health if it had none and telling the other players; when the
   motion ends it chooses its next action.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            next = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, next);
}

/* Gets up as in the previous step, but first turns round when it was lying in the motion 0x2C, and uses the other
   get-up motion.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            next = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, next);
}

/* Action 4, step 6: lies face down (motion 0x32, turned round when it fell in motion 0x28) until its wait ends,
   then gets up through action 4, step 7; piece 5 starts the motion again.
   Games: File 2 only.
   Versions: Japanese. */
void func_00581BA0(Thing *t) {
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        GammaHunter_PlayMotion(t, 0x32, 0.0f);
        Actor_SetTrackRestartMarks((ActorD *)t); /* mark every animation layer to start over */
        break;
    }
}
