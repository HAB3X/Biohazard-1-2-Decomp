/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_dart_and_swoop_f2.c */
/* Giant bee (type 6), File 2: the dart attack step and the movement in a swoop. */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_giant_bee_decls.h"
#include "gamedecl.h"
#include "hit_shapes_decls.h"
#include "enums/floor_kind.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD40];
    f32 floorY;              /* 0xD40: the height of the floor below it */
    u8 padD44[0xD48 - 0xD44];
    Vec3 swoop;              /* 0xD48: its movement while it swoops */
    u8 padD54[0xD70 - 0xD54];
    s16 swoopTimer;          /* 0xD70 */
} DartGiantBee;


void Sound_StartFromBank(Thing *t, u8 id, s32 a);
void GiantBee_PlayMotionNoBlend(Thing *t, s32 motion, f32 start);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
s16 S16_ClampAbs(s16 v, s16 limit);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantBee_FlyOn(Thing *t);
s32 Enemy_HasTouchedCharacter(Thing *t);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut, Vec3 *pointOut, s16 yawOffset, f32 len);

/* Action 2. Darts at its target: rises and turns to the target for 15 frames, darts along its heading for up to 10
   frames or until it meets something, then turns round and flies on.
   File 2 only. */
void GiantBee_DartAttackStep(Thing *t) {
    Vec3 normal;
    Vec3 point;
    Vec3 v;
    void *target = t->target;

    t->posture = 3;
    t->noFloor = 1; /* it is not put on the floor */
    if (target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            t->timer1 = 15;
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
                t->timer1 = 10;
                t->parts[33] &= 0xFE;
                Sound_StartFromBank(t, 0x6D, 1);
            }
            break;
        case 3:
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
            Vec3_Add(t->pos, t->pos, &t->unkCC);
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
            } else if (--t->timer1 <= 0 || GiantBee_FindWallAhead(
                                             t, &normal, &point, 0, 50.0f)) {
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

/* Moves the bee along its heading in a swoop: the offset swings up and down every 12 frames and speeds up to 40
   units a frame, but never goes through the floor.
   File 2 only. */
void GiantBee_MoveInSwoop(Thing *t) {
    DartGiantBee *bee = (DartGiantBee *)t;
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
