/* BOTH GAMES | game > enemies > licker > licker_fall_from_surface.c */
/* Licker (type 0): action 3, the step in which it falls from the surface it was knocked off
   (Licker_FallFromSurfaceStep).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "alpha_hunter_actions.h"
#include "dog_f1.h"
#include "vu0.h"
#include "game_enemies_licker_decls.h"

#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
#define Licker_ChangeAction \
    Licker_StartActionSavingOld
#endif

/* The members of a dropping actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xAC];
    f32 fallSpeed;
    u8 padB0[0xD0 - 0xB0];
    f32 gravity;
    u8 padD4[VER(0xBA3, 0xBBB) - 0xD4];
    s8 posture;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[VER(0xC40, 0xC5C) - VER(0xBA6, 0xBBE)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    u8 padD0C[VER(0xD18, 0xD30) - VER(0xD0C, 0xD24)];
    f32 alignQuat[4];
    u8 padD28[VER(0xD2C, 0xD44) - VER(0xD28, 0xD40)];
    f32 surfaceOfs;
} HopView;

void Licker_SetMotion(DrawObjFull *t, s32 motion,
                                                                                     f32 start);
void Licker_ChangeAction(DrawObjFull *t, s32 act, s32 step);

void Char_BounceHeadingOffWall(Actor *o, f32 *v);
void Licker_StartFall(DrawObjFull *o, f32 height, f32 speed);
/* Action 3, step 4: the licker falls from the surface it was knocked off. It plays its let-go motion (0x26); then it is
   not put on the floor (noFloor, the byte at 0xBA5), counts as on the floor (posture 0), turns away from the surface it
   left (Char_BounceHeadingOffWall) and falls (motion 0x27), from 10 game units a frame downward and faster each frame
   (Licker_StartFall), until its fall time ends or it is down at 31.3 game units above its floor (D_00239E80); then it
   goes down (action 4, step 0). Its drop height is its height above that point, or 0.001 (D_00239E14) when that is
   nothing.
   Runs every frame it is in action 3, step 4; you see it fall to the floor.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_FallFromSurfaceStep(DrawObjFull *o) {
    HopView *v = (HopView *)o;
    f32 height;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x26, 0.0f);
        return;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            /* Not put on the floor while it falls; the fall starts. */
            v->unkBA5 = 1;
            height = o->pos[1] - (D_00239E80 + v->surfaceOfs);
            v->dropHeight = height;
            if (height == 0.0f) {
                v->dropHeight = D_00239E14;
            }
            v->posture = 0;
            Char_BounceHeadingOffWall(&o->actor, v->refVec);
            Licker_StartFall(o, v->dropHeight, -10.0f);
            Licker_SetMotion(o, 0x27, 0.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        return;
    case 2:
        v->unkBA5 = 1;
        /* Falling: faster each frame, until its time ends or it is down. */
        v->fallSpeed -= v->gravity;
        o->pos[1] += v->fallSpeed;
        if (--o->timer1 < 0 || o->pos[1] <= D_00239E80 + v->surfaceOfs) {
            o->pos[1] = D_00239E80 + v->surfaceOfs;
            Licker_ChangeAction(o, 4, 0);
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 3 (hurt), step 3: a hit knocks the licker off the wall or ceiling it holds on to. You see it jerk (motion
   0x24), fly off the surface turning face down, then drop (motion 0x25) to the floor, where it is down.
   Runs every frame it is in action 3 (Licker_RunHurtAction), step 3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_KnockedOffSurfaceStep(DrawObjFull *o) {
    HopView *v = (HopView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Licker_SetMotion(o, 0x24, 0.0f);
        break;
    case 1: /* at frame 8 it is pushed off, straight out from the surface */
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (!(o->motionTracks[0].frame < 8.0f)) {
            o->act[2]++; /* on to the next piece */
            /* For 16 60ths of a second (a quarter of a second) it flies straight out from the surface at 5 game units a
               60th; gravity pulls gFrameStep units a frame more each frame. */
            o->timer0 = 16 / gFrameStep;
            Vec3_Scale(o->forward, v->refVec, 5.0f * gFrameStep);
            v->fallSpeed = 0.0f;
            v->gravity = gFrameStep;
        }
        break;
    case 2: /* flies off, turning to face down, then starts falling to the floor (motion 0x25) */
        v->fallSpeed -= v->gravity;
        Vec3_Add(o->pos, o->pos, o->forward);
        /* While the count runs: tip its up direction down a little each frame, turning it face down; when it ends: stop
           flying sideways and face fully down. */
        if (--o->timer0 > 0) {
            v->refVec[1] -= 0.3f;
            flvecNormalize(v->refVec);
            Quat_AlignToAxis(v->alignQuat, v->refVec, 1);
        } else if (o->timer0 == 0) {
            o->forward[0] = o->forward[2] = 0.0f;
            v->refVec[1] = -2.0f;
            flvecNormalize(v->refVec);
            Quat_AlignToAxis(v->alignQuat, v->refVec, 1);
        }
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            f32 height;

            o->act[2]++; /* on to the next piece */
            v->unkBA5 = 1; /* it is not put on the floor */
            Licker_SetMotion(o, 0x25, 0.0f);
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            /* The height to fall: down to a little above the floor; never 0. */
            height = o->pos[1] - (31.3f + v->surfaceOfs);
            v->dropHeight = height;
            if (height == 0.0f) {
                v->dropHeight = 0.001f;
            }
            v->posture = 0;
            Char_BounceHeadingOffWall((Actor *)o, v->refVec);
            Licker_StartFall(o, v->dropHeight, v->fallSpeed);
        }
        break;
    case 3: /* falls until it reaches the floor, then is down (action 4, step 0) */
        v->unkBA5 = 1; /* it is not put on the floor */
        v->fallSpeed -= v->gravity;
        o->pos[1] += v->fallSpeed;
        if (--o->timer1 < 0 || o->pos[1] <= 31.3f + v->surfaceOfs) {
            Licker_ChangeAction(o, 4, 0); /* to Licker_FallDownStep */
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}
