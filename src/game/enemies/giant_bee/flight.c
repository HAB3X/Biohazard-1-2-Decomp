/* BOTH GAMES | game > enemies > giant bee > flight.c */
/* The giant bee (enemy type 6): its swoop past the target, its glide to a stop, and its sting dive.
   Frames here are game frames, 30 a second in play; distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "vu0.h"
#include "giant_bee.h"
#include "enums/floor_kind.h"

/* Action 1, step 15: the bee swoops past its target. It dives forward for 16 frames (about half a second), slows for 8,
   bobs in place until its wait (timer1) ends, then speeds up again over 60 frames along a curve and flies on: a bee of
   kind 1 (unk_4 1, the kind that stays near one point) hovers (action 1, step 14), kind 0 (the kind that roams) chases
   (step 4). It keeps turning toward its target the whole time.

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start, running on into 1; 1 dive; 2 slow down (never below the floor); 3 bob; 4 speed up.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_SwoopAndBob(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    Vec3 off;

    switch (t->act[2]) {
    case 0:
        /* 16 frames of dive: forward speed builds by 20 / 16 game units a frame each frame; it sinks 1.0 to 1.8 game
           units a frame (at random). */
        t->act[2]++; /* on to the next piece */
        t->spin[1] = t->timer0;
        t->timer2 = 16;
        t->accel[2] = 20.0f / (f32)t->timer2;
        bee->swoop = gGiantBeeForwardStep;
        t->accel[1] = -((f32)((random_number(1) % 5) * 2 + 10) / 10.0f);
        bee->swoopTimer = 6;
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* fall through: piece 0 runs on into piece 1 in the same frame */
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        GiantBee_TurnTowardTarget(t);
        GiantBee_MoveInSwoop(t);
        /* Then 8 frames to lose that speed. */
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer2 = 8;
            t->accel[2] = bee->swoop.z / (f32)t->timer2;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        GiantBee_TurnTowardTarget(t);
        GiantBee_MoveInSwoop(t);
        if (t->floorKind != FLOOR_KIND_NONE) {
            if (t->pos[1] < bee->lowerHeight) {
                t->pos[1] = bee->lowerHeight;
            }
        }
        /* Stopped: start bobbing (row by its kind). */
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
            GiantBee_Bob(t, 0, t->unk_4);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        GiantBee_TurnTowardTarget(t);
        GiantBee_Bob(t, 1, t->unk_4);
        /* Wait over: 60 frames to speed up, along its facing. accel[2] is now an angle that grows 1.5 degrees a
           frame up to 90. */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer2 = 60;
            t->accel[2] = 0.0f;
            t->accel[1] = 90.0f / (f32)t->timer2;
            t->spin[1] = t->rot[1];
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        GiantBee_TurnTowardTarget(t);
        GiantBee_Bob(t, 1, t->unk_4);
        t->accel[2] += t->accel[1];
        if (!(t->accel[2] < 90.0f)) {
            t->accel[2] = 90.0f;
        }
        /* Its speed is gGiantBeeForwardStep times the sine of that angle: from nothing to full speed. */
        Vec3_Scale(&off.x, &gGiantBeeForwardStep.x,
                   Angle_Sin16((s16)(65536.0f * t->accel[2] / 360.0f + 0.5f) & 0xFFFF));
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->spin[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        if (--t->timer2 <= 0) {
            if (t->unk_4 == 1) {
                GiantBee_StartAction(t, 1, 0xE);
            } else {
                GiantBee_StartAction(t, 1, 4);
            }
        }
        break;
    }
}

/* Action 1, step 16: the bee glides to a stop. It slows to a hover over 30 frames (1 second), hovers until its wait
   (timer1: 10, 20 or 30 frames) ends, speeds up again over 30 frames and wanders in the air (action 1, step 11).

   When the game runs it: every frame of the step. In: t, the bee. Out: nothing.
   Pieces: 0 start, running on into 1; 1 slow down; 2 hover; 3 speed up.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GiantBee_GlideStopAndGo(Thing *t) {
    BeeTail *bee = (BeeTail *)t;
    Vec3 off;

    switch (t->act[2]) {
    case 0:
        /* Its speed drops by its top speed (gGiantBeeTopSpeed) / 30 each frame. */
        t->act[2]++; /* on to the next piece */
        t->spin[1] = t->timer0;
        t->timer2 = 30;
        bee->swoop = gGiantBeeForwardStep;
        t->accel[2] = gGiantBeeTopSpeed[0] / (f32)t->timer2;
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* fall through: piece 0 runs on into piece 1 in the same frame */
    case 1:
        /* Slow down (never backward) and move along its flight heading. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        bee->swoop.z -= t->accel[2];
        if (bee->swoop.z <= 0.0f) {
            bee->swoop.z = 0.0f;
        }
        off = bee->swoop;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->spin[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        /* Hover; then 30 frames to speed up along its facing. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer2 = 30;
            bee->swoop.z = 0.0f;
            t->spin[1] = t->rot[1];
        }
        break;
    case 3:
        /* Speed up to its top speed, then wander. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!((bee->swoop.z += t->accel[2]) < gGiantBeeTopSpeed[0])) {
            bee->swoop.z = gGiantBeeTopSpeed[0];
        }
        off = bee->swoop;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->spin[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        if (--t->timer2 <= 0) {
            GiantBee_StartAction(t, 1, 0xB);
        }
        break;
    }
}

/* Action 2, step 1: the sting dive. The bee rises 2 game units a frame for 15 frames (half a second) while it turns to
   face its target (at most 0x800 a frame, about 11 degrees; 0x10000 is a full turn), then plays its buzz (sound 0x81 of
   its sound bank) and dives at the target for 40 frames (1.3 seconds), weaving from side to side and up and down. Its
   move starts at nothing and changes each frame by its push: down 1.8 and forward 0.8 game units a frame. The side and
   forward swing turns round every 20 frames; the up and down swing turns first after 10 frames, then every 20. During
   the dive its body can touch (and sting) and nothing can hit it. Then it flies on (GiantBee_FlyOn). With no target it
   does nothing.
   When the game runs it: every frame of the step; you see it rise, buzz and swoop down at you. In: t, the bee. Out:
   nothing.
   Pieces: 0 start; 1 rise and aim; 2 dive.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void GiantBee_StingDive(Thing *t) {
    Thing *target = t->target;
    BeeTail *bee = (BeeTail *)t;
    Vec3 off;

    t->posture = 3; /* in the air */
    t->noFloor = 1; /* it is not put on the floor */
    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 15;
        t->accel[1] = 2.0f;
        GiantBee_PlayMotion(t, 8, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->pos[1] += t->accel[1];
        t->rot[1] += S16_ClampAbs(t->targetAngle, 0x800);
        /* Risen: start the dive. Its move starts at nothing and changes by accel each frame (down 1.8, forward
           0.8); the side and forward swing turns every 20 frames, the up and down first after 10, then every 20. */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            bee->swoop.x = 0.0f;
            bee->swoop.y = 0.0f;
            bee->swoop.z = 0.0f;
            t->accel[0] = 0.0f;
            t->accel[1] = kMinusOnePointEight;
            t->accel[2] = kPointEight;
            bee->swoopTimer = 40;
            t->timer0 = 40;
            t->timer1 = bee->swoopTimer / 2;
            t->timer2 = bee->swoopTimer / 4;
            t->contactFlags &= ~1; /* its body counts in hits and collision again */
            Sound_StartFromBank((SndOwner *)t, 0x81, 1);
            GiantBee_PlayMotion(t, 0x18, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        /* Dive: build the move, keep its forward speed at least gGiantBeeTopSpeed, and move along its facing. */
        t->moveFlags |= MOVE_NO_HITS; /* for this frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(&bee->swoop.x, &bee->swoop.x, t->accel);
        if (bee->swoop.z <= gGiantBeeTopSpeed[0]) {
            bee->swoop.z = gGiantBeeTopSpeed[0];
        }
        off = bee->swoop;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[1] += off.y;
        t->pos[2] += off.z;
        /* Turn the swings round. */
        if (--t->timer1 <= 0) {
            t->timer1 = bee->swoopTimer / 2;
            t->accel[0] = -t->accel[0];
            t->accel[2] = -t->accel[2];
        }
        if (--t->timer2 <= 0) {
            t->timer2 = bee->swoopTimer / 2;
            t->accel[1] = -t->accel[1];
        }
        /* 40 frames: the dive is over. */
        if (--t->timer0 <= 0) {
            t->contactFlags |= 1; /* left out of hits and collision */
            GiantBee_FlyOn(t);
        }
        break;
    }
}

