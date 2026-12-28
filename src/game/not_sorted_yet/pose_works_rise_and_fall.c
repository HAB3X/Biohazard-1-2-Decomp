/* BOTH GAMES | game > not sorted yet > pose_works_rise_and_fall.c */
/* Things the enemies throw or drop that move on their own once made (shots, each run every frame by Shot_Update): one
   that drops straight down for up to three seconds, two that are thrown and fall to the floor, and a helper that steps
   a point toward another.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "shot_pose.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "enemy_ai.h"
#include "low_detail_zombie.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "neptune_shark.h"
#include "game_not_sorted_yet_decls.h"
#include "zone_proxy_and_fixed_pose_decls.h"
#include "pose_works_rise_and_fall_decls.h"

/* On the US and PAL File 1 discs the falling pose work reads this value from a place of its own. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern f32 gFallingPoseAccel;
#else
#define gFallingPoseAccel D_00239D7C
#endif

/* A pose work that rises: its height (pos y) grows by a speed that itself grows each frame. */
typedef struct {
    s8 active;
    s8 visible;
    u8 pad2[6];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 timer;          /* 0x0C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xC4 - 0x44];
    f32 speed;          /* 0xC4 */
    u8 padC8[0xD0 - 0xC8];
    f32 accel;          /* 0xD0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags;           /* 0x115 */
    u8 pad116[0x13F - 0x116];
    u8 hit;             /* 0x13F: set while it has a hit to answer */
} RisingWork;
/* A pose work that is thrown and falls: its velocity (x, y, z, one spare) and the acceleration added to the second
   and third each frame. */
typedef struct {
    s8 active;
    s8 visible;
    u8 pad2[3];
    u8 turn;            /* 0x05: quarter turns of its start heading */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[0x28 - 9];
    s32 owner;          /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 heading;        /* 0x92 */
    u8 pad94[0xC0 - 0x94];
    f32 vel[4];         /* 0xC0 */
    f32 accel[2];       /* 0xD0 */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} FallingWork;
extern f32 kMinusPointEight;
void Shot_HideAndFree(void *w);
void Actor_AddRotatedVelocity(void *w);
void Effect_SpawnThrownLiquid();

/* File 1's queen leech spit (shot kind 11; the queen leech fires four at once from its head): each one drops straight
   down, starting at 0.8 game units a frame and falling 0.07 a frame faster each frame (D_00239D58), and ends after 3
   seconds or as soon as it hits something (byte 0x13F is set). Runs every frame as the shot's step (Shot_Update). Its
   name says it rises, but the code moves it down.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void tick_rising_pose_work(RisingWork *w) {
    switch (w->state) {
    case 0:
        w->state++;
        w->visible = 1; /* drawn */
        w->speed = kMinusPointEight;
        w->accel = D_00239D58;
        w->timer = 0x3C / gFrameStep * 3;
    case 1:
        w->pos[1] += w->speed;
        w->speed += w->accel;
        if (w->hit != 0 || --w->timer <= 0) {
            w->state++;
            w->flags |= 1;
            Shot_HideAndFree(w);
        }
        return;
    }
}

/* Takes one step from a start point toward an end point, but only when the end is close. When the distance between them
   is no more than the step length plus a margin (both in game units), it writes a step of that length pointing at the
   end and answers 1; when it is further it answers 0. Hit_SweepBall uses it when a swung weapon's hit ball is checked
   against a character, to move the ball's centre toward the character. File 2 does not use it, so its build leaves it
   out.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Vec3_StepTowardIfClose(const f32 *from, const f32 *to, f32 *out, f32 step, f32 slack) {
    f32 dir[3];

    if (step + slack < flAbs(flvecCalcDistance(from, to))) {
        return 0;
    }
    dir[0] = to[0] - from[0];
    dir[1] = to[1] - from[1];
    dir[2] = to[2] - from[2];
    flvecNormalize(dir);
#ifdef VERSION_F1_PAL
    /* SLES_515.89 gives the point reached, not the step to it. */
    out[0] = from[0] + dir[0] * step;
    out[1] = from[1] + dir[1] * step;
    out[2] = from[2] + dir[2] * step;
#else
    out[0] = dir[0] * step;
    out[1] = dir[1] * step;
    out[2] = dir[2] * step;
#endif
    return 1;
}

/* A thing an enemy throws that falls to the floor (shot kind 13; the code that throws it is still in assembly). Runs
   every frame as the shot's step (Shot_Update). On its first frame it turns its start heading by its own number of
   quarter turns and starts moving 8 game units a frame up and 4 a frame the way it faces; each frame after, it falls
   1.4 a frame faster (D_00239D74) and moves 0.4 a frame faster the way it faces (D_00239D78). When it reaches the floor
   it stops there and ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void tick_falling_pose_work(FallingWork *w) {
    Mat44 unused;
    u8 kind;

    /* A matrix (a grid of numbers for a place and a turn) that is set up but never used. */
    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->vel[0] = 0;
        w->vel[1] = 8.0f;
        w->vel[2] = -4.0f;
        w->vel[3] = 0;
        w->accel[0] = D_00239D74;
        w->accel[1] = D_00239D78;
        w->heading += (s16)(w->turn << 14);
        break;
    case 1:
        Actor_AddRotatedVelocity(w);
        w->vel[1] += w->accel[0];
        w->vel[2] += w->accel[1];
        w->floor = Coll_GetFloorHeight(w->pos, &kind, 0xFF);
        if (w->pos[1] <= w->floor) {
            w->state++;
            w->pos[1] = w->floor;
            w->flags |= 1;
            Shot_HideAndFree(w);
        }
        break;
    }
}

/* Another thrown thing that falls to the floor (shot kind 16; the code that throws it is still in assembly). Runs every
   frame as the shot's step (Shot_Update). It works as tick_falling_pose_work does, but starts 4 game units a frame up
   and 8 a frame away from the way it faces, and moves 0.2 a frame faster that way each frame (D_00239D7C); and on its
   first frame it adds two extra parts to itself (numbers 0 and 1, through Effect_SpawnThrownLiquid, in File 1 still in
   assembly).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void tick_upward_falling_pose_work(FallingWork *w) {
    Mat44 unused;
    u8 kind;

    /* A matrix (a grid of numbers for a place and a turn) that is set up but never used. */
    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->vel[0] = 0;
        w->vel[1] = 4.0f;
        w->vel[2] = 8.0f;
        w->vel[3] = 0;
        w->accel[0] = D_00239D74;
        w->accel[1] = gFallingPoseAccel;
        w->heading += (s16)(w->turn << 14);
        Effect_SpawnThrownLiquid(w->owner, w, 0, 0, 0);
        Effect_SpawnThrownLiquid(w->owner, w, 1, 0, 0);
        break;
    case 1:
        Actor_AddRotatedVelocity(w);
        w->vel[1] += w->accel[0];
        w->vel[2] += w->accel[1];
        w->floor = Coll_GetFloorHeight(w->pos, &kind, 0xFF);
        if (w->pos[1] <= w->floor) {
            w->state++;
            w->pos[1] = w->floor;
            w->flags |= 1;
            Shot_HideAndFree(w);
        }
        break;
    }
}

/* Launches a thrown pose work along an arc chosen by its turn index (or its owner's counter when turn is 0xFF),
   attaches its contact descriptor, lands it on the floor (noting kind-0x81 surfaces) and releases it after a delay.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Shot_UpdateThrownBottle(ThrownItemWork *w) {
    u8 kind;
    f32 probe[3];
    Mat44 unused;
    s32 r;

    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->landedSpecial = 0;
        if (w->turn != 0xFF) {
            w->vel[0] = D_006D5520[(s32)w->turn % 4];
            w->vel[1] = D_006D5540[(s32)w->turn % 4];
            w->vel[2] = D_006D5560[(s32)w->turn % 6];
            w->accel[0] = 0.0f;
            w->accel[1] = D_006D5590[(s32)w->turn % 5];
            w->accel[2] = D_006D55C0[(s32)w->turn % 6];
            Sound_StartFromBank((DrawObjFull *)w, 0x50, 1);
            w->heading = 0;
        } else {
            r = ((u8 *)w->owner)[VER(0xCF2, 0xD0A)];
            w->vel[0] = D_006D5530[r % 4];
            w->vel[1] = D_006D5550[r % 4];
            w->vel[2] = D_006D5578[r % 6];
            w->accel[0] = 0.0f;
            w->accel[1] = D_006D55A4[r % 5];
            w->accel[2] = D_006D55D8[r % 6];
            w->timer = 30 / gFrameStep;
            w->heading = 0;
        }
        w->angleX = 0;
        w->angleZ = 0;
        if (w->turn == 0 || w->turn == 0xFF) {
            Effect_SpawnThrownLiquid((s32)w->owner, w, 0, 0, 0);
        }
        Effect_SpawnThrownLiquid((s32)w->owner, w, 1, 0, 0);
        w->boxA.w = 50.0f;
        w->boxA.x = 0.0f;
        w->boxA.y = 0.0f;
        w->boxA.z = 0.0f;
        w->boxB = w->boxA;
        break;
    case 1:
        if (w->hit != 0) {
            w->state = 3;
            w->landedSpecial = 2;
            w->flags |= 1;
            break;
        }
        if (w->turn == 0xFF) {
            if (--w->timer <= 0) {
                Sound_StartFromBank((DrawObjFull *)w, 0x50, 1);
                w->turn = 0;
            }
        }
        Actor_AddRotatedVelocity(w);
        w->vel[0] += w->accel[0];
        w->vel[1] += w->accel[1];
        w->vel[2] += w->accel[2];
        if (w->vel[1] <= 0.0f) {
            *(Vec3 *)probe = *(Vec3 *)w->pos;
            probe[1] += 200.0f;
            w->floor = Coll_GetFloorHeight(probe, &kind, 0x81);
            if (kind != 0x81) {
                w->floor = Coll_GetFloorHeight(probe, &kind, 0xFF);
            }
            if (w->pos[1] < w->floor) {
                w->state++;
                w->pos[1] = w->floor;
                w->timer = 180 / gFrameStep;
                Effect_SpawnThrownLiquid((s32)w->owner, w, 2, 0, 0);
                if (kind == 0x81) {
                    w->landedSpecial = 1;
                    Effect_SpawnThrownLiquid((s32)w->owner, w, 3, 0, 0);
                }
            }
        }
        break;
    case 2:
        if (--w->timer < 0) {
            w->flags |= 1;
            Shot_HideAndFree(w);
        }
        break;
    case 3:
        Shot_HideAndFree(w);
        break;
    }
}
