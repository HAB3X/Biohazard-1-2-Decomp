/* BOTH GAMES | game > enemies > dog > dog_motion_and_actions.c */
/* Cerberus, the zombie dog (enemy type 2): starting an animation (Dog_ChangeMotion), starting an action
   (Dog_StartAction), going down, aiming the head (File 2's copy), and starting a turn to the target.

   Games: Both games.
   Versions: Japanese. */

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
/* Starts one of the dog's animations ("motions", known by number), from the given frame. Most changes cut straight to
   the new one. It blends over 10 frames in two cases: while moving (action 1), unless it comes from the two
   turn-to-target animations (0xE, 0xF) or the thrown-back one (0x1F); and while hurt, from thrown back (0x1F) into
   the tumble (0x24). An animation that is already playing is not restarted: it moves on one frame.
   Called whenever a step starts an animation. Frames are animation frames.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in dog_change_motion_f2.c, with more blends.

   Games: File 1 only.
   Versions: Japanese. */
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

/* Sends the dog down (action 4). A dead dog whose set brings it back (respawn 1) fades away (step 5); any other lies
   down (step 1).
   Called when the dog falls.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Dog_StartDown(Thing *t) {
    if (t->hp <= 0 && gEnemySets[t->set].respawn == 1) {
        Dog_StartAction(t, 4, 5);
    } else {
        Dog_StartAction(t, 4, 1);
    }
}

/* Starts an action at a step, from its first piece, and keeps the action and step it leaves (prevAct). It sets the new
   step's timers and tells the other players' machines.
   Called by every step that moves on.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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

/* Puts the dog's head and neck straight at once: clears the head-track angles, their steps per frame and whether it
   was looking at something.
   Called at set-up and when the dog picks a new target.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Dog_StraightenUpperBody(Thing *t) {
    FIELD(t, s16, VER(0xD08, 0xD20)) = t->pushB.v = FIELD(t, s16, VER(0xD04, 0xD1C)) =
        FIELD(t, s16, VER(0xD06, 0xD1E)) = FIELD(t, u8, VER(0xD01, 0xD19)) = 0;
}

#ifdef VERSION_F2
/* Turns the dog's neck and head a step toward the angles asked for.

   The angles are kept within about 34 degrees (0x17FF, 6143 65536ths of a turn) each way. The current angles move
   toward them, spread over the frames left on its head-turn timer. The up-and-down angle is then dropped, so only the
   sideways turn is used. The neck (bone 16 of its skeleton) turns by half the angle and the head (bone 17) by all of
   it, on top of the pose the animation gives them. In: t, the dog; angles, the up-and-down and sideways angles
   wanted. Out: nothing (angles is changed).

   Code note: 2 pi (the number that turns a part of a turn into the angle unit the maths uses) is written out here,
   not taken from kTwoPi, as the original did, so the rebuilt game matches byte for byte. The game plays the same.
   Runs every frame from Dog_UpdateHeadTrack; you see the dog's head turn. Angles: 0x10000 is a full turn.
   Name: worked out from what it does.

   How the games differ: File 1 has its own copy in dog_f1.c.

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

/* Starts an about-turn toward the target: the turn animation for that side (0xF for a target at a negative angle, else
   0xE), from frame 12. It keeps the angle to turn, for the turn step to use.
   Called when the rushing dog finds you behind it; you see it spin round.
   Name: worked out from what it does.

   How the games differ: File 2's turn animations are 0xD and 0xC.

   Games: Both games.
   Versions: Japanese. */
void Dog_StartTurnToTarget(Thing *t) {
    t->turnStep = t->targetAngle;
    if (t->targetAngle < 0) {
        Dog_ChangeMotion(t, VER(0xF, 0xD), 12.0f);
    } else {
        Dog_ChangeMotion(t, VER(0xE, 0xC), 12.0f);
    }
}

/* Starts a turn on the move toward the side the target is on: animation 0xA and a turn of 313 (0x139) 65536ths of a
   turn the one way for a target at a negative angle, else animation 9 and the same turn the other way. The turn is
   multiplied by the frame step, so it is about 3.4 degrees a frame at the normal 30 frames a second.
   Called when the rushing dog finds you to its side; you see it turn.
   Name: worked out from what it does.

   How the games differ: File 2's animations are 9 and 8.

   Games: Both games.
   Versions: Japanese. */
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
/* Starts the first animation of a dog that has just been set up: a dog that starts down (action 4) lies still (frame
   102 of animation 0x2B, lying); any other starts the animation number its set-up gave it (kept with its step).
   Called once, at set-up.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in dog_update_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_StartSetupMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotion(t, 0x2B, 102.0f, 0.0f);
    } else {
        Enemy_StartMotion(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}
