/* FILE 1 ONLY | game > enemies > scissortail > scissortail_sent_pose_f1.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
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
#include "player_movement.h"

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *a, f32 *b, f32 *c);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Scissortail_StartMotion(Thing *t, s32 id);

/* Online: whether the scissortail can glide to the place and heading another player's console sent for it, so it
   looks the same on every screen. The shared slide code asks it through its table of enemy handlers
   (enemy_handlers_f1.c) when such a message comes. It can when it is on the floor (posture, the byte at 0xBA3, 0),
   slides are not blocked (slideBlock, 0xCCB, 0), a place was sent (hasSaved 1) for one of its moving-about steps 0 to
   11 (the walking, turning and chasing steps; the later steps change surface, hide or glide already), and the place
   is less than 500 game units away. It keeps the way there (toTarget), the turn (turnError) and whether it is more
   than 200 game units away (farBand: then it runs). Returns 1 when it can, else 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scissortail_CanGlideToSentPose(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    if (FIELD(t, u8, VER(0xBA3, 0xBBB)) == 0) {
        if (FIELD(t, u8, VER(0xCCB, 0xCE3)) == 0) {
            if (t->hasSaved == 1) {
                switch (t->savedKind) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                    Vec3_Sub(t->toTarget, t->savedPos, t->pos);
                    d = flvecCalcLength(t->toTarget);
                    t->turnError = t->savedYaw - t->yaw;
                    if (d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        t->farBand = 0;
                    } else {
                        t->farBand = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* Action 1 (moving about), step 19: online, the scissortail glides to the place and heading another player's console
   sent, so it looks the same on every screen. Over 20 frames (two thirds of a second at 30 a second) it moves an
   equal part of the way each frame in its walking motion (8), or its running motion (9) when the slide is long
   (slideRun, set from Scissortail_CanGlideToSentPose's farBand: over 200 game units). Then it takes the sent place,
   heading, action and timers.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_GlideToSentPose(Thing *t) {

    t->moveFlags = 5; /* for this frame: walls do not stop it (1), nothing can hit it (4) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->slideTime = 0x14;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->slideRun != 0) {
            Scissortail_StartMotion(t, 9);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Scissortail_StartMotion(t, 8);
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
