/* FILE 2 ONLY | game > enemies > dog > dog_fade_away_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: a dead dog fading away (Dog_FadeAwayStepF2). */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "regis_licker.h"


s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Dog_StartAction(ActorD *a, s32 act, s32 step);
void Enemy_SendChangedMessage(ActorD *a, s32 x);

/* Action 4, step 5: a dead dog fades out over one second.

   Pieces:
     0  its health is 0; start a one-second count (60 / frame step frames: 30 at the normal 30 frames a second; kept
        in two timers)
     1  each frame its colour and see-through level drop with the count. At the end it goes hidden (action 5, step 4,
        where it waits to come back), its hidden step is kept as 5 (step 4 plus 1) and the other players are told
        (message 50, the hidden step)
   Nothing can hit it or aim at it meanwhile; its animation is held still (speed 0).
   Runs every frame of the step; you see the body fade away.

   How the games differ: File 1's Dog_FadeAwayStep goes to hidden step 5. */
void Dog_FadeAwayStepF2(ActorD *a) {
    s16 left;
    s32 frames;
    s32 level;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201;
    a->moveFlags |= 4; /* for this frame: nobody pushes it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->hp = 0; /* no health left */
        frames = 60 / gFrameStep;
        a->timer0 = frames;
        a->timer1 = frames;
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Dog_StartAction(a, 5, 4);
            a->hiddenStep = 5;
            gEnemySets[a->set].hiddenStep = 5;
            Enemy_SendChangedMessage(a, 0x32);
        } else {
            level = (a->timer1 * 0xFF) / a->timer0;
            a->color[2] = level;
            a->color[1] = level;
            a->color[0] = level;
            a->color[3] = level;
        }
        break;
    }
    Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
}
