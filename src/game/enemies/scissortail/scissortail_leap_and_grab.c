/* BOTH GAMES | game > enemies > scissortail > scissortail_leap_and_grab.c */
/* The scissortail: leaping down at its target from a wall or ceiling, and clinging to a character it has caught.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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
#include "vu0.h"
#ifdef VERSION_F2
/* File 2 takes the touched character with its own function. */
#define Enemy_TakeTouchedAsTarget Enemy_TakeCachedTarget
#endif
#include "scissortail_leap_and_grab_decls.h"


#ifndef VERSION_F2
/* Attack, step 1: the scissortail leaps along the floor at its target.

   What the player sees: the scissortail crouches, leaps the way it faces, 300 or 700 game units far (act[3] 0 or 1),
   and grabs a character it touches on the way. Otherwise it lands and picks what to do next.
   When the game runs it: once a frame while the scissortail is in action 2, step 1.
   In: t, the scissortail. Out: nothing. Without a target, nothing happens.

   The pieces, by the number in act[2]:
        0  the crouch (animation 0x13)
        1  wait for its timer; then leap (animation 0x14)
        2  the flight. High enough and early in the animation its attack can hurt (and sound 0x19 plays); late and low,
           it stops. If it caught someone it can take: grab (step 3)
        3  land at the floor height noted before the leap (animation 0x15)
        4  when the landing ends, pick its response to the target
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_StepLeap(Thing *t) {
    ScissortailLeapView *v = (ScissortailLeapView *)t;
    f32 floor;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Scissortail_StartMotion(t, 0x13);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        v->canGrab = 0;
        t->timer0 = 0;
        break;
    case 1:
        if (--t->timer1 < 0) {
            RangePair range = D_0023ACB8;
            Vec3 dir = {0};

            t->act[2]++;
            Scissortail_StartMotion(t, 0x14);
            dir.z = range.v[t->act[3]] / 32.0f * gFrameStep;
            flvecRotY(&dir, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)v->leap = dir;
            t->unkC40 = t->act[3] == 0 ? 1.5f : 1.0f;
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        break;
    case 2:
        t->noFloor = 1;
        t->pos[0] += v->leap[0];
        t->pos[2] += v->leap[2];
        floor = t->floorY;
        if (t->timer0 == 0 && t->layers[0].frame < 16.0f && t->pos[1] - floor > D_00239E20) {
            v->bits &= ~1;
            Sound_StartFromBank((SndOwner *)t, 0x19, 1);
            t->timer0 = 1;
        } else if (!(t->layers[0].frame <= 16.0f) && t->pos[1] - floor < D_00239E20) {
            v->bits |= 1;
        }
        if (v->canGrab == 1 && Enemy_TakeTouchedAsTarget(t)) {
            v->inFront = Char_IsInFrontOf((DrawObjFull *)t, t->target, 0);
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
#endif

/* Attack, step 2: the scissortail leaps down from a wall or ceiling.

   What the player sees: the scissortail crouches, springs off the wall, turns in the air to land feet first, and grabs
   a character it touches on the way. Otherwise it lands and picks what to do next.
   When the game runs it: once a frame while the scissortail is in action 2, step 2.
   In: t, the scissortail. Out: nothing.

   The pieces, by the number in act[2]:
        0  the crouch (animation 0x13); the wait is its timer plus the animation's length
        1  wait; then spring off (animation 0x14) at 15.625 game units a 60th of a second (times gFrameStep), straight
           ahead
        2  the flight. For 22 60ths of a second (about a third of a second) it falls faster and faster and its body
           turns from the wall's slope to upright (its up direction rises by the stored constant D_00239D7C a frame);
           after that it counts as on the floor. High enough and early in the animation, its attack can hurt (and sound
           0x19 plays); late and low, it stops. If it caught someone it can take: grab (step 3)
        3  land at the floor height noted before the leap (animation 0x15)
        4  when the landing ends, pick its response to the target
   Name: worked out from what it does.

   How the games differ: File 1 does nothing without a target. File 2 sets enemy flag 0x2000 on a grab.

   Games: Both games.
   Versions: Japanese. */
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
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 0x13);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        v->canGrab = 0;
        t->timer0 = 0;
        t->timer1 += (s16)((s16)w->endFrame / (s16)gFrameStep);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Vec3 dir = {0};

            t->act[2]++; /* on to the next piece */
            Scissortail_StartMotion(t, 0x14);
            t->timer0 = 22 / gFrameStep;
            dir.z = 15.625f * gFrameStep;
            flvecRotY(&dir, VER(kTwoPi, D_00239D30) * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)v->leap = dir;
            w->fallAccel = gFrameStep;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        t->noFloor = 1; /* it is not put on the floor */
        Vec3_Add(t->pos, t->pos, v->leap);
        if (--t->timer0 > 0) {
            Vec3 at = D_006DE6F0; /* a point a little ahead of it, to keep turning toward */

            t->skipRootMotion = 1; /* its animation does not move it this frame */
            v->leap[1] -= w->fallAccel;
            w->normal[1] += D_00239D7C;
            flvecNormalize(w->normal);
            Quat_AlignToAxis(w->tilt, w->normal, 1);
            Vec3_Add(&at.x, &at.x, t->pos);
            t->rot[1] += S16_ClampAbs((s16)heading_to_target_aligned((HeadingView *)t, &at.x) - t->rot[1],
                t->turnSpeed);
        } else if (t->timer0 == 0) {
            /* Upright now: on the floor (posture 0). unkC40 keeps how far it still has to drop, over 174 (what the 174
               stands for is not known yet). */
            v->leap[1] = 0.0f;
            t->posture = 0;
            t->unkC40 = (t->pos[1] - v->landY) / 174.0f;
        }
        /* Higher above the floor than the stored height D_00239E20 and before animation frame 16: its attack can hurt
           (mark 1 of its contact byte off) and its leap sound (0x19) plays; past frame 16 and lower: it stops. */
        floor = t->floorY;
        if (t->timer0 == 0 && t->layers[0].frame < 16.0f && t->pos[1] - floor > D_00239E20) {
            v->bits &= ~1;
            Sound_StartFromBank((SndOwner *)t, 0x19, 1);
            t->timer0 = 1;
        } else if (!(t->layers[0].frame <= 16.0f) && t->pos[1] - floor < D_00239E20) {
            v->bits |= 1;
        }
        if (v->canGrab == 1 && Enemy_TakeTouchedAsTarget(t)) {
            v->inFront = Char_IsInFrontOf((DrawObjFull *)t, t->target, 0);
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000; /* File 2 marks the grab */
#endif
            Scissortail_SetAction(t, 2, 3);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            v->bits |= 1;
        }
        break;
    case 3:
        t->act[2]++; /* on to the next piece */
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

/* Attack, step 3: the scissortail clings to a character it caught.

   What the player sees: the scissortail jumps onto the character from the front or from behind and holds on. It comes
   off when the hold runs out, when the character shakes it off or throws it, or when the character is nearly dead; then
   it drops to the floor.
   When the game runs it: once a frame while the scissortail is in action 2, step 3.
   In: t, the scissortail. Out: nothing. Without a target, nothing happens.

   The pieces, by the number in act[2]:
        0   jump on (animation 0x16 from behind, 0x17 from the front), at a set offset from the character
        1   when on: hold (animation 0x18); the character is told it is held (answer 0x62)
        2   holding. In order: one of the two is on floor that does not allow it: let go (answer 0x63; piece 3). The
            character has 1 health point left: drop off (piece 5). The character answers 5: thrown off (piece 4).
            The character answers 4 or has left its "being held" state: shaken off (piece 3). The hold's animation
            has been played out: let go (piece 3)
        3   one second; then the dropping animation (0x1A)
        4   100 60ths of a second (about 1.7 seconds); then the thrown-off animation (0x1B)
        5   play that animation to its end
        10, 11  land (animation 0x15); then pick its response, or die (action 4) with no health
   Name: worked out from what it does.

   How the games differ: File 2 keeps enemy flag 0x2000 set until piece 10.

   Games: Both games.
   Versions: Japanese. */
void Scissortail_GrabTarget(Thing *t) {
    ScissortailLeapView *v = (ScissortailLeapView *)t;
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, and it moves as far as its animation does */
#ifdef VERSION_F2
    if (t->act[2] < 10) { /* File 2 marks the grab until piece 10 */
        t->enemyFlags |= 0x2000;
    }
#endif
    switch (t->act[2]) {
    case 0: {
        Vec3 ofs;

        t->noFloor = 1; /* it is not put on the floor */
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        if (v->inFront == 0) {
            Scissortail_StartMotion(t, 0x16);
        } else {
            Scissortail_StartMotion(t, 0x17);
        }
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        ofs = D_006DE700; /* where it holds on, beside the character */
        flvecRotY(&ofs, VER(kTwoPi, D_00239D30) * (s32)(u16)t->rot[1] / 65536.0f);
        Vec3_Add(t->pos, target->pos, &ofs.x);
        break;
    }
    case 1:
        t->noFloor = 1; /* it is not put on the floor */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            *(Vec3 *)t->pos = *(Vec3 *)target->pos;
            Scissortail_StartMotion(t, 0x18);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            t->timer1 = 1;
            ((ScissortailLeapView *)target)->canGrab = 0x62;
        }
        break;
    case 2:
        if (Enemy_BothOnUnmarkedFloor(t) == 0) {
            t->act[2]++; /* on to the next piece */
            ((ScissortailLeapView *)target)->canGrab = 0x63;
            t->timer0 = 60 / gFrameStep;
            break;
        }
        if (target->hp == 1) {
            t->act[2] = 5;
            t->unkC40 = 0.0f; /* the dropping animation (0x1A) from its start (Scissortail_StartMotion reads unkC40) */
            Scissortail_StartMotion(t, 0x1A);
            break;
        }
        if (v->canGrab == 5) {
            t->act[2] = 4;
            t->timer0 = 100 / gFrameStep; /* 100 60ths: about 1.7 seconds */
            break;
        }
        if (v->canGrab == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            t->timer0 = 60 / gFrameStep;
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                t->act[2]++; /* on to the next piece */
                ((ScissortailLeapView *)target)->canGrab = 0x63;
                t->timer0 = 60 / gFrameStep;
            }
        }
        break;
    case 3:
        if (--t->timer0 < 0) {
            t->act[2] = 5;
            t->unkC40 = 156.0f; /* the dropping animation from its animation frame 156 */
            Scissortail_StartMotion(t, 0x1A);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 4:
        if (--t->timer0 < 0) {
            t->act[2] = 5;
            Scissortail_StartMotion(t, 0x1B);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 10;
        }
        break;
    case 10:
        t->act[2]++; /* on to the next piece */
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
