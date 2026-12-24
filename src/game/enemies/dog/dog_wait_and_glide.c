/* BOTH GAMES | game > enemies > dog > dog_wait_and_glide.c */
/* Cerberus, the zombie dog (enemy type 2): waiting hidden for its enemy set (Dog_WaitOutDelayStep) and gliding to the
   pose another machine sent (Dog_GlideToSentPose). */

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
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Dog_StartAction(Thing *t, s32 a, s32 b);
void Dog_ChangeMotion(Thing *t, s32 id, f32 blend);

/* A dog hidden until its enemy set calls it while this machine owns the room; after the number of seconds the set
   gives it tells the others and enters action 5, step 3.
   Both games. */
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

/* Glides the dog over 20 frames to the pose another player sent, walking with motion 5 (8 when it is more than 200
   away), then takes over the action and timers sent with it.
   Both games. */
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
