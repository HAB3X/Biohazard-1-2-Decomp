/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_dart_and_swoop_f1.c */
/* Giant bee (type 6), File 1: tilting the bee and moving it, and the movement in a swoop. */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "ver.h"
#include "object.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_giant_bee_decls.h"
#include "shared_decls.h"
#include "enums/act_giant_bee.h"
#include "enums/floor_kind.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD00];
    f32 normal[3];           /* 0xD00: the wall's normal */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD28: the height of the floor below it */
    u8 padD2C[0xD30 - 0xD2C];
    Vec3 swoop;              /* 0xD30: its movement while it swoops */
    u8 padD3C[0xD58 - 0xD3C];
    s16 swoopTimer;          /* 0xD58 */
} GiantBee;


void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
void GiantBee_CommitMovement(Thing *t);

/* Builds the bee's tilt from the surface it clings to and moves it for this frame; while it changes surface (action
   1, step 7) its matrix takes its new place first.
   File 1 only. */
void GiantBee_ApplyTiltAndMove(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    if (t->act[0] == GIANT_BEE_ACT_MOVE && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    Quat_AlignToAxis(bee->tilt, bee->normal, t->posture);
    GiantBee_CommitMovement(t);
}

/* Moves the bee along its heading in a swoop: the offset swings up and down every 12 frames and speeds up to 40
   units a frame, but never goes through the floor.
   File 1 only. */
void GiantBee_MoveInSwoop(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    Vec3 d;

    bee->swoop.y += t->unkD0;
    if (--bee->swoopTimer <= 0) {
        bee->swoopTimer = 12;
        t->unkD0 = -t->unkD0;
    }
    bee->swoop.z += t->unkD4;
    if (!(bee->swoop.z < 40.0f)) {
        bee->swoop.z = 40.0f;
    }
    d = bee->swoop;
    flvecRotY(&d.x, kTwoPi * (f32)(s32)(u16)t->turnStep / 65536.0f);
    t->pos[0] += d.x;
    t->pos[1] += d.y;
    t->pos[2] += d.z;
    if (t->floorKind != FLOOR_KIND_NONE && t->pos[1] < bee->floorY) {
        t->pos[1] = bee->floorY;
    }
}

void Sound_StartFromBank(Thing *t, u8 sound, s32 a);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
s32 Enemy_HasTouchedCharacter(Thing *t);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut, Vec3 *pointOut, s16 yawOffset, f32 len);
void GiantBee_PlayMotionNoBlend(Thing *t, s32 m, f32 d);
void GiantBee_FlyOn(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);

/* Action 2. Darts at its target: rises and turns to the target for 15 frames, darts along its heading for up to 10
   frames or until it meets something, then turns round and flies on.
   File 1 only. */
void GiantBee_DartAttackStep(Thing *t) {
    Vec3 hit;
    Vec3 normal;
    Vec3 v;
    void *tg = t->target;
    t->posture = 3;
    t->noFloor = 1; /* it is not put on the floor */
    if (tg != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            t->timer1 = 0xF;
            t->unkD0 = 2.0f;
            GiantBee_PlayMotion(t, 8, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            break;
        case 1:
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
            t->pos[1] += t->unkD0;
            t->rot[1] += S16_ClampAbs(t->targetAngle, 0x800);
            if (--t->timer1 <= 0) {
                t->act[2]++; /* on to the next piece */
                GiantBee_PlayMotion(t, 0xB, 0.0f);
                Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            }
            break;
        case 2:
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
            if (!(t->layers[0].frame < 24.0f)) {
                t->act[2]++; /* on to the next piece */
                v = D_006FC240;
                flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
                *(Vec3 *)&t->unkCC = v;
                t->timer1 = 0xA;
                t->parts[33] &= 0xFE;
                Sound_StartFromBank(t, 0x6D, 1);
            }
            break;
        case 3:
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
            Vec3_Add((f32 *)t->pos, (f32 *)t->pos, (f32 *)&t->unkCC);
            if (t->floorKind != FLOOR_KIND_NONE) {
                if (!(t->floorY < t->pos[1])) {
                    t->pos[1] = t->floorY;
                }
            }
            if (Enemy_HasTouchedCharacter(t)) {
                t->act[2]++; /* on to the next piece */
                t->parts[33] |= 1;
                request_spatial_actor_sound_bank12(t, 8, 0);
                GiantBee_PlayMotion(t, 0xC, 0.0f);
            } else if (--t->timer1 <= 0 ||
                    GiantBee_FindWallAhead(t, &hit, &normal, 0, 50.0f)) {
                t->act[2]++; /* on to the next piece */
                t->parts[33] |= 1;
                GiantBee_PlayMotion(t, 0xC, 0.0f);
            }
            break;
        case 4:
            if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
                t->rot[1] += (s16)0x8000;
                GiantBee_PlayMotionNoBlend(t, 2, 48.0f);
                GiantBee_FlyOn(t);
            }
            break;
        }
    }
}
