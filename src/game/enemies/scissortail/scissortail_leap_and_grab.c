/* BOTH GAMES | game > enemies > scissortail > scissortail_leap_and_grab.c */
/* The scissortail's leap down at its target and its grab. */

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
#include "vu0.h"
#ifdef VERSION_F2
/* File 2's own versions of these. */
#define Enemy_TakeCandidateTarget Enemy_TakeCachedTarget
#endif
#include "scissortail_leap_and_grab_decls.h"


/* Attack step 2, as func_00626050 from a wall or ceiling: waits out its crouch plus the motion's length,
   then springs off (motion 0x14) at 15.625 units a frame times gFrameStep, falling ever faster and turning its back
   to the floor for 22 game frames, after which it is upright (posture 0). It grabs a target on the way like the
   floor leap, lands at 0xD28 (motion 0x15) and picks its response.
   File 2 has no empty-target test, marks the grab in enemyFlags (0x2000), and its fields sit 0x18 further on.
   Both games. */
void Scissortail_LeapDownAttack(Thing *t) {
    ScissortailLeapView *v = (ScissortailLeapView *)t;
    WallLeapView *w = (WallLeapView *)t;
    f32 floor;

#ifndef VERSION_F2
    if (t->target == NULL) { /* File 2 has no empty-target test */
        return;
    }
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Scissortail_StartMotion(t, 0x13);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        v->canGrab = 0;
        t->timer0 = 0;
        t->timer1 += (s16)((s16)w->endFrame / (s16)gFrameStep);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Vec3 dir = {0};

            t->act[2]++;
            Scissortail_StartMotion(t, 0x14);
            t->timer0 = 22 / gFrameStep;
            dir.z = 15.625f * gFrameStep;
            flvecRotY(&dir, VER(kTwoPi, D_00239D30) * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)v->leap = dir;
            w->fallAccel = gFrameStep;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 2:
        t->noFloor = 1;
        Vec3_Add(t->pos, t->pos, v->leap);
        if (--t->timer0 > 0) {
            Vec3 at = D_006DE6F0;

            t->skipRootMotion = 1;
            v->leap[1] -= w->fallAccel;
            w->normal[1] += D_00239D7C;
            flvecNormalize(w->normal);
            Quat_AlignToAxis(w->tilt, w->normal, 1);
            Vec3_Add(&at.x, &at.x, t->pos);
            t->rot[1] += S16_ClampAbs((s16)heading_to_target_aligned((HeadingView *)t, &at.x) - t->rot[1],
                t->turnSpeed);
        } else if (t->timer0 == 0) {
            v->leap[1] = 0.0f;
            t->posture = 0;
            t->unkC40 = (t->pos[1] - v->landY) / 174.0f;
        }
        floor = t->floorY;
        if (t->timer0 == 0 && t->layers[0].frame < 16.0f && t->pos[1] - floor > D_00239E20) {
            v->bits &= ~1;
            Sound_StartFromBank((SndOwner *)t, 0x19, 1);
            t->timer0 = 1;
        } else if (!(t->layers[0].frame <= 16.0f) && t->pos[1] - floor < D_00239E20) {
            v->bits |= 1;
        }
        if (v->canGrab == 1 && Enemy_TakeCandidateTarget(t)) {
            v->inFront = Char_IsInFrontOf((DrawObjFull *)t, t->target, 0);
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000; /* File 2 marks the grab */
#endif
            Scissortail_SetAction(t, 2, 3);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            v->bits |= 1;
        }
        break;
    case 3:
        t->act[2]++;
        t->pos[1] = v->landY;
        Scissortail_StartMotion(t, 0x15);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Scissortail_ReactToTarget(t);
        }
        break;
    }
}

/* Attack step 3: grabs its target. It springs onto the target from in front or behind (motion 0x16 or 0x17), sits
   on it at an offset turned with its own heading, then holds on (motion 0x18) and marks the target's byte 0xB1E 0x62.
   It lets go (0x63) when the hold ends or the target breaks free, gets thrown when the target's byte asks (4 or 5),
   falls off when the target dies (health 1), lands (motion 0x15) and picks its response, or action 4 at no health.
   File 2 marks the grab in enemyFlags (0x2000) until step 10.
   Both games. */
void Scissortail_GrabTarget(Thing *t) {
    ScissortailLeapView *v = (ScissortailLeapView *)t;
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
#ifdef VERSION_F2
    if (t->act[2] < 10) { /* File 2 marks the grab until step 10 */
        t->enemyFlags |= 0x2000;
    }
#endif
    switch (t->act[2]) {
    case 0: {
        Vec3 ofs;

        t->noFloor = 1;
        t->act[2]++;
        t->posture = 0;
        if (v->inFront == 0) {
            Scissortail_StartMotion(t, 0x16);
        } else {
            Scissortail_StartMotion(t, 0x17);
        }
        t->skipRootMotion = 1;
        ofs = D_006DE700;
        flvecRotY(&ofs, VER(kTwoPi, D_00239D30) * (s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(t->pos, target->pos, &ofs.x);
        break;
    }
    case 1:
        t->noFloor = 1;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            *(Vec3 *)t->pos = *(Vec3 *)target->pos;
            Scissortail_StartMotion(t, 0x18);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            t->timer1 = 1;
            ((ScissortailLeapView *)target)->canGrab = 0x62;
        }
        break;
    case 2:
        if (test_actor_target_floor_bit_clear(t) == 0) {
            t->act[2]++;
            ((ScissortailLeapView *)target)->canGrab = 0x63;
            t->timer0 = 60 / gFrameStep;
            break;
        }
        if (target->hp == 1) {
            t->act[2] = 5;
            t->unkC40 = 0.0f;
            Scissortail_StartMotion(t, 0x1A);
            break;
        }
        if (v->canGrab == 5) {
            t->act[2] = 4;
            t->timer0 = 100 / gFrameStep;
            break;
        }
        if (v->canGrab == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            t->timer0 = 60 / gFrameStep;
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                t->act[2]++;
                ((ScissortailLeapView *)target)->canGrab = 0x63;
                t->timer0 = 60 / gFrameStep;
            }
        }
        break;
    case 3:
        if (--t->timer0 < 0) {
            t->act[2] = 5;
            t->unkC40 = 156.0f;
            Scissortail_StartMotion(t, 0x1A);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 4:
        if (--t->timer0 < 0) {
            t->act[2] = 5;
            Scissortail_StartMotion(t, 0x1B);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 10;
        }
        break;
    case 10:
        t->act[2]++;
        Scissortail_StartMotion(t, 0x15);
        break;
    case 11:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                Scissortail_ReactToTarget(t);
            } else {
                Scissortail_SetAction(t, 4, 0);
            }
        }
        break;
    }
}
