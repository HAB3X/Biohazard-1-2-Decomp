/* FILE 1 ONLY | game > enemies > scissortail > scissortail_snap_to_surface_f1.c */
/* Scissortail (type 36).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
#include "severed_arms.h"


/* The surface it clings to. */
typedef struct {
    u8 pad0[0xD00];
    f32 surfaceNormal[3];   /* 0xD00 */
    f32 surfacePoint[3];    /* 0xD0C */
    f32 alignment[4];       /* 0xD18: the quaternion that turns it to the surface */
} ClingView;

s32 Scissortail_ProbeNearestWall(Actor *t, f32 *normal, f32 *point);
void Scissortail_StartMotion(Thing *t, s32 motion);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: empty parameter list accepts
   Thing * while agreeing with player_3.c. */
s32 Actor_AdvanceMotionTracks(void *t, f32 speed);
void Scissortail_ReactToTarget(Thing *t);
void Scissortail_StartIdle(Thing *t);

/* Moves it onto the surface found next to it, plays motion 8 for two seconds and then goes for a target or idles.
   Name: from a community label, not checked against the game.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_SnapToSurfaceAndPlayMotion8(Thing *t) {
    ClingView *v = (ClingView *)t;

    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->enemyFlags |= 0x301;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        if (Scissortail_ProbeNearestWall(&t->actor, v->surfaceNormal, v->surfacePoint) != 0) {
            Quat_AlignToAxis(v->alignment, v->surfaceNormal,
                    (s8)t->posture);
            Vec3_Add(t->pos, v->surfacePoint, v->surfaceNormal);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        } else {
            t->posture = 0;
        }
        Scissortail_StartMotion(t, 8);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 120 / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            if (Enemy_PickTarget(t, 0xFA) != 0) {
                Scissortail_ReactToTarget(t);
            } else {
                Scissortail_StartIdle(t);
            }
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}
