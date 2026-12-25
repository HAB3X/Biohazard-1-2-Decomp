/* BOTH GAMES | game > not sorted yet > pose_works_rise_and_fall.c */
/* Things that move on their own (shot steps): one rises for three seconds, two are thrown and fall until they reach
   the floor, and a helper that steps toward a point.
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
void func_00548520(s32 owner, void *w, s32 a, s32 b, s32 c);

/* A thing that rises: it starts moving at -0.8 game units a frame and its speed grows by D_00239D58 each frame;
   after 3 seconds (90 frames at 30 a second), or as soon as it is hit, it ends. It is a shot step: Shot_Update runs
   it every frame.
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

/* When to is no further from from than step + slack (game units), writes into out a step of length step toward it
   and answers 1; otherwise answers 0. Hit_SweepBall uses it to pull a hit point in.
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
    out[0] = dir[0] * step;
    out[1] = dir[1] * step;
    out[2] = dir[2] * step;
    return 1;
}

/* A thing that is thrown and falls: it turns by its own number of quarter turns, starts moving 8 game units a frame
   up and 4 back, slows by its pulls each frame (D_00239D74, D_00239D78), and when it reaches the floor it stops
   there and ends. It is a shot step: Shot_Update runs it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void tick_falling_pose_work(FallingWork *w) {
    Mat44 unused;
    u8 kind;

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

/* Like tick_falling_pose_work but thrown 4 game units a frame up and 8 forward, with its own pull (D_00239D7C), and
   it starts two trails on its owner at the start (func_00548520). It is a shot step: Shot_Update runs it every
   frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void tick_upward_falling_pose_work(FallingWork *w) {
    Mat44 unused;
    u8 kind;

    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->vel[0] = 0;
        w->vel[1] = 4.0f;
        w->vel[2] = 8.0f;
        w->vel[3] = 0;
        w->accel[0] = D_00239D74;
        w->accel[1] = D_00239D7C;
        w->heading += (s16)(w->turn << 14);
        func_00548520(w->owner, w, 0, 0, 0);
        func_00548520(w->owner, w, 1, 0, 0);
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
