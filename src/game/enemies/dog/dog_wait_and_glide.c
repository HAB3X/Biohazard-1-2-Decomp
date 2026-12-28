/* BOTH GAMES | game > enemies > dog > dog_wait_and_glide.c */
/* Cerberus, the zombie dog (enemy type 2): waiting hidden for its enemy set (Dog_WaitOutDelayStep) and gliding to the
   pose another player's machine sent (Dog_GlideToSentPose).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "giant_spider_f1_decls.h"

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Dog_StartAction(Thing *t, s32 a, s32 b);
void Dog_ChangeMotion(Thing *t, s32 id, f32 blend);

/* Action 5, step 2: a hidden dog waits until its enemy set is let loose, then waits the set's start delay, then drops
   in.

   Pieces:
     0  hide it
     1  on the machine that runs the room: when the set is released, its timer gets the set's start delay: a number
        of seconds, times 60 divided by the frame step, so 30 frames a second at the normal rate
     2  when the timer runs out: its hidden step is kept as 4 (step 3 plus 1), the other players are told (message
        50, the hidden step) and it drops in (action 5, step 3)
   Each frame walls do not stop it, nothing can hit it, it is not put on the floor and its animation does not move it.
   Runs every frame of the step; you see nothing until the dog drops in.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Dog_WaitOutDelayStep(Thing *t) {
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(t->room)) {
            if (gEnemySets[t->set].released != 0) {
                t->act[2]++; /* on to the next piece */
                t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            }
        }
        break;
    case 2:
        if (--t->timer1 < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 4;
            gEnemySets[t->set].hiddenStep = 4;
            Enemy_SendChangedMessage(t, 0x32);
            Dog_StartAction(t, 5, 3);
        }
        break;
    }
}

/* Moves the dog smoothly to the place and pose another player's machine sent, then carries on with the action sent.

   When the game runs it: online, when a dog this machine does not run must catch up. In: t, the dog. Out: nothing.

   Pieces:
     0  spread the move and the turn over 20 frames (two thirds of a second); walk (animation 5), or run (animation 8)
        when the sender said it was running
     1  each frame move and turn a share. On the last frame put it exactly where it was sent, and take the sent
        action, step, piece, variant and timers
   Each frame walls do not stop it, nothing can hit it and its animation does not move it.
   Name: worked out from what it does.

   How the games differ: File 2's running animation is 7.

   Games: Both games.
   Versions: Japanese. */
void Dog_GlideToSentPose(Thing *t) {

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->slideRun != 0) {
            Dog_ChangeMotion(t, VER(8, 7), 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Dog_ChangeMotion(t, 5, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] = t->rot[1] + t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}
