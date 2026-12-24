/* BOTH GAMES | game > enemies > giant bee > flight.c */
/* Giant bee (type 6): shared swoop, hover-and-go and diving sting actions. */

#include "vu0.h"
#include "giant_bee.h"
#include "enums/floor_kind.h"

/* Action 1, step 11. Swoops toward its target, bobs in place, then arcs forward into step 4 or 14.
   Both games. */
void GiantBee_SwoopAndBob(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Vec3 off;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->spin[1] = t->timer0;
        t->timer2 = 16;
        t->accel[2] = 20.0f / (f32)t->timer2;
        bee->swoop = D_006FC1F8;
        t->accel[1] = -((f32)((random_number(1) % 5) * 2 + 10) / 10.0f);
        bee->swoopTimer = 6;
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* no break: the next piece runs at once, in the same frame */
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        GiantBee_TurnTowardTarget(t);
        GiantBee_MoveInSwoop(t);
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
            if (t->pos[1] < bee->floorY) {
                t->pos[1] = bee->floorY;
            }
        }
        if (--t->timer2 <= 0) {
            t->act[2]++; /* on to the next piece */
            GiantBee_Bob(t, 0, t->unk_4);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        GiantBee_TurnTowardTarget(t);
        GiantBee_Bob(t, 1, t->unk_4);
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
        Vec3_Scale(&off.x, &D_006FC1F8.x, Angle_Sin16((s16)(65536.0f * t->accel[2] / 360.0f + 0.5f) & 0xFFFF));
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

/* Action 1, step 15. Brakes to a hover, waits out timer1, then accelerates back into step 11.
   Both games. */
void GiantBee_GlideStopAndGo(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Vec3 off;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->spin[1] = t->timer0;
        t->timer2 = 30;
        bee->swoop = D_006FC1F8;
        t->accel[2] = D_006FC200[0] / (f32)t->timer2;
        GiantBee_PlayMotion(t, 2, 48.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* no break: the next piece runs at once, in the same frame */
    case 1:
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer2 = 30;
            bee->swoop.z = 0.0f;
            t->spin[1] = t->rot[1];
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!((bee->swoop.z += t->accel[2]) < D_006FC200[0])) {
            bee->swoop.z = D_006FC200[0];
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

/* Action 2, step 1. Rises briefly while aiming, then dives forward for 40 frames with contact 0x81.
   Both games. */
void GiantBee_StingDive(Thing *t) {
    Thing *target = t->target;
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Vec3 off;

    t->posture = 3;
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
            t->contactFlags &= ~1;
            Sound_StartFromBank((SndOwner *)t, 0x81, 1);
            GiantBee_PlayMotion(t, 0x18, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(&bee->swoop.x, &bee->swoop.x, t->accel);
        if (bee->swoop.z <= D_006FC200[0]) {
            bee->swoop.z = D_006FC200[0];
        }
        off = bee->swoop;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[1] += off.y;
        t->pos[2] += off.z;
        if (--t->timer1 <= 0) {
            t->timer1 = bee->swoopTimer / 2;
            t->accel[0] = -t->accel[0];
            t->accel[2] = -t->accel[2];
        }
        if (--t->timer2 <= 0) {
            t->timer2 = bee->swoopTimer / 2;
            t->accel[1] = -t->accel[1];
        }
        if (--t->timer0 <= 0) {
            t->contactFlags |= 1;
            GiantBee_FlyOn(t);
        }
        break;
    }
}

