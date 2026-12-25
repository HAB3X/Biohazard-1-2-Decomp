/* FILE 2 ONLY | game > enemies > dog > dog_fade_away_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: a dead dog fading away (Dog_FadeAwayStepF2).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "regis_licker.h"


s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Dog_StartAction(ActorD *a, s32 act, s32 step);
void Enemy_SendChangedMessage(ActorD *a, s32 x, s32 slot, s32 y);

/* Action 4, step 5: a dead dog fades out over one second.

   Pieces:
     0  its health is 0; start a one-second count (60 / frame step frames: 30 at the normal 30 frames a second; kept
        in two timers)
     1  each frame its colour and see-through level drop with the count. At the end it goes hidden (action 5, step 4,
        where it waits to come back), its hidden step is kept as 5 (step 4 plus 1) and the other players are told
        (message 50, the hidden step)
   Nothing can hit it or aim at it meanwhile; its animation is held still (speed 0).
   Runs every frame of the step; you see the body fade away.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_FadeAwayStep goes to hidden step 5.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_FadeAwayStepF2(ActorD *a) {
    s16 left;
    s32 q;
    s32 slot;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->hp = 0; /* no health left */
        q = 60 / gFrameStep;
        a->timer0 = q;
        a->timer1 = q;
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Dog_StartAction(a, 5, 4);
            a->unkC48 = 5;
            slot = a->set;
            gEnemySets[slot].hiddenStep = 5;
            Enemy_SendChangedMessage(a, 0x32, slot, 5);
        } else {
            q = (a->timer1 * 0xFF) / a->timer0;
            a->unkCE6 = q;
            a->unkCE5 = q;
            a->unkCE4 = q;
            a->unkCE7 = q;
        }
        break;
    }
    Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
}
