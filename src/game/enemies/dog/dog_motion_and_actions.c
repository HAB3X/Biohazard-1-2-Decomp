/* BOTH GAMES | game > enemies > dog > dog_motion_and_actions.c */
/* Cerberus, the zombie dog (enemy type 2): changing its motion (Dog_ChangeMotion), starting an action
   (Dog_StartAction), going down, and turning round to its target. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
#include "regis_licker.h"
#include "game_enemies_dog_decls.h"
#include "dog_motion_and_actions_decls.h"


void Dog_StartAction(Thing *t, s32 act, s32 step);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed); /* > 0: the motion has ended */
void Dog_StartStepTimers(Thing *t);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);

/* NOT USED BY FILE 2: its own is in game/enemies/dog/dog_change_motion_f2.c. */
/* Starts a motion, blending into it over 10 frames in action 1 (except from motions 0xE, 0xF and 0x1F) and from motion
   0x1F into 0x24 in action 3; File 2's rule has more cases. A motion that is playing already plays on.
   File 1 only. */
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1 && cur != 0x1F && cur != 0xF && cur != 0xE) {
            blend = 10.0f;
        } else if (t->act[0] == 3 && motion == 0x24 && cur == 0x1F) {
            blend = 10.0f;
        } else if (cur == 0x14 && motion == 0x15) {
            blend = 0.0f;
        }
        Enemy_StartMotion(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Goes to action 4: step 5 when the dog is dead and its set says so, else step 1.
   Both games. */
void Dog_StartDown(Thing *t) {
    if (t->hp <= 0 && gEnemySets[t->set].unk43[1] == 1) {
        Dog_StartAction(t, 4, 5);
    } else {
        Dog_StartAction(t, 4, 1);
    }
}

/* Starts an action at a step, keeping the previous pair.
   Both games. */
void Dog_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Dog_StartStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Puts the dog's upper body straight by clearing its turn offsets.
   Both games. */
void Dog_StraightenUpperBody(Thing *t) {
    FIELD(t, s16, VER(0xD08, 0xD20)) = t->pushB.v = FIELD(t, s16, VER(0xD04, 0xD1C)) =
        FIELD(t, s16, VER(0xD06, 0xD1E)) = FIELD(t, u8, VER(0xD01, 0xD19)) = 0;
}

#ifdef VERSION_F2
/* Clamps the head-track angles to about 34 degrees, steps the current angles toward them over the remaining
   frames, then turns neck bone 16 by half of them and head bone 17 by all of them on top of their posed rotations.
   File 2 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: 2 pi as a literal here, not
   kTwoPi, for the original's float registers.
   Games: File 2 only.
   Versions: Japanese. */
void Dog_StepHeadTrack(Thing *t, s16 *angles) {
    DogTrackView *v = (DogTrackView *)t;
    FlBone **bones;

    if (angles[1] >= 0x1800) {
        angles[1] = 0x17FF;
    }
    if (angles[1] < -0x17FF) {
        angles[1] = -0x17FF;
    }
    if (angles[0] >= 0x1800) {
        angles[0] = 0x17FF;
    }
    if (angles[0] < -0x17FF) {
        angles[0] = -0x17FF;
    }
    if (v->trackTimer == 0) {
        v->trackTimer = 1;
    }
    v->stepX = (angles[0] - v->curX) / v->trackTimer;
    v->stepY = (angles[1] - v->curY) / v->trackTimer;
    v->trackTimer--;
    v->curX += v->stepX;
    v->curY += v->stepY;
    angles[0] = v->curX;
    angles[1] = v->curY;
    angles[0] = 0;
    bones = (FlBone **)((Slot1468 *)t->model)->blockTable;
    Mtx_SetAngles(angles[0] / 2 + CONV(bones[16]->cur[1][0]), angles[1] / 2 + CONV(bones[16]->cur[1][1]),
                  CONV(bones[16]->cur[1][2]), (Mat44 *)bones[16]->local);
    flCalcTransSISub(bones[16], (f32 *)bones[5], bones[5]->cur[0][0], bones[5]->cur[0][1], bones[5]->cur[0][2]);
    Mtx_SetAngles(angles[0] + CONV(bones[17]->cur[1][0]), angles[1] + CONV(bones[17]->cur[1][1]),
                  CONV(bones[17]->cur[1][2]), (Mat44 *)bones[17]->local);
    flCalcTransSISub(bones[17], (f32 *)bones[16], bones[16]->cur[0][0], bones[16]->cur[0][1], bones[16]->cur[0][2]);
}
#endif

/* Starts to turn round to its target, with the motion for that side from frame 12, and keeps the angle.
   Both games. */
void Dog_StartTurnToTarget(Thing *t) {
    t->turnStep = t->targetAngle;
    if (t->targetAngle < 0) {
        Dog_ChangeMotion(t, VER(0xF, 0xD), 12.0f);
    } else {
        Dog_ChangeMotion(t, VER(0xE, 0xC), 12.0f);
    }
}

/* Starts to turn toward the side its target is on, by a set angle a game frame.
   Both games. */
void Dog_StartTurnToTargetSide(Thing *t) {
    if (t->targetAngle < 0) {
        Dog_ChangeMotion(t, VER(0xA, 9), 0.0f);
        t->turnStep = gFrameStep * -0x139;
    } else {
        Dog_ChangeMotion(t, VER(9, 8), 0.0f);
        t->turnStep = gFrameStep * 0x139;
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* NOT USED BY FILE 2: its own is in game/enemies/dog/dog_update_f2.c. */
/* Starts the motion of a dog that has just been set up: lying down (from frame 102 of its lying motion) in action 4,
   else the motion in the action's fourth number.
   File 1 only. */
void Dog_StartSetupMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotion(t, 0x2B, 102.0f, 0.0f);
    } else {
        Enemy_StartMotion(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}
