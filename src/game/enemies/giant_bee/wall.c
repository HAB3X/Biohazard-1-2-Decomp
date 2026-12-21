/* BOTH GAMES | game > enemies > giant bee > wall.c */
/* Giant bee. Follow walls and pursue a target. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "enemy_ai.h"

#ifdef VERSION_F2
#define D_00239CD0 D_2492C0
#endif

extern f32 D_00239CD0;

typedef struct {
    u8 pad0[0xC0];
    f32 delta[3];
    u8 padCC[VER(0xD00, 0xD18) - 0xCC];
    f32 refVec[3];
    Vec3 contact;
    f32 alignQuat[4];
    f32 lowerHeight;
    f32 upperHeight;
    u8 padD30[0xC];
    f32 velocity;
    f32 acceleration;
    s16 bounceTimer;
    s16 savedMotion;
    u8 padD48[0x10];
    s16 wobbleTimer;
} WallView;


s32 func_00346C50(const f32 *from, const f32 *to);



/* Both games. */
/* Remembers what the bee was doing and starts action 1, step 7 (turning onto another surface).
   Both games. */
static inline void save_surface_turn(Enemy *t) {
    WallView *v = (WallView *)t;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    v->savedMotion = t->unk520;
    t->act[3] = t->act[1];
    t->act[1] = 7;
}

/* Both games. */
/* As save_surface_turn, at the given sub-step.
   Both games. */
static inline void start_surface_turn(Enemy *t, s32 step) {
    save_surface_turn(t);
    t->act[2] = step;
}

f32 flvecInnerProduct(const f32 *a, const f32 *b);

/* Both games. */
/* Puts the bee on the wall it touched: turns it to face along it (turned half way round when it hangs on a ceiling and
   the wall runs across its normal), stands it off the wall by its radius and takes the wall's normal as its own.
   Both games. */
static inline void turn_onto_wall(Enemy *t, const Vec3 *hit, const Vec3 *normal, const Vec3 *origin) {
    WallView *v = (WallView *)t;
    s32 reverse;
    f32 radius = 74.0f;

    save_surface_turn(t);
    reverse = 0;
    if (!t->unkBA3) {
        t->act[2] = 2;
    } else {
        t->act[2] = 3;
    }
    if (t->unkBA3 == 2) {
        if (flvecInnerProduct(v->refVec, &normal->x) == 0.0f) {
            t->rot[1] = func_00346C50(&normal->x, &origin->x);
            reverse = 1;
        } else {
            t->rot[1] = func_00346C50(&origin->x, &normal->x);
        }
    } else {
        t->rot[1] = func_00346C50(&normal->x, &origin->x);
    }
    t->unk54A |= 1;
    t->pos[0] = hit->x + normal->x * radius;
    t->pos[1] = hit->y + normal->y * radius;
    t->pos[2] = hit->z + normal->z * radius;
    GiantBee_CommitMovement(t);
    if (reverse) {
        t->rot[1] += 0x8000;
    }
    t->unkC36 = 7;
    v->contact = *hit;
    *(Vec3 *)v->refVec = *normal;
}





/* Both games. */
/* Lowers the bee 5 units, not below the floor of the room.
   Both games. */
static inline void descend_to_floor(Enemy *t, WallView *v) {
    if ((t->pos[1] -= 5.0f) <= v->lowerHeight) {
        t->pos[1] = v->lowerHeight;
    }
}


/* Both games. */
/* Raises or lowers the bee toward its target: below the ceiling when it flies (unkBA7), else clear of the floor and
   of the target.
   Both games. */
static inline void adjust_pursuit_height(Enemy *t, Enemy *target) {
    WallView *v = (WallView *)t;

    if (t->unkBA7) {
        if (!(v->upperHeight - 100.0f <= t->pos[1])) {
            t->pos[1] += 10.0f;
        } else if (v->upperHeight - 20.0f < t->pos[1]) {
            t->pos[1] -= 10.0f;
        }
    } else if (t->unk174 != 0xFF) {
        f32 height = target == NULL ? v->lowerHeight : target->pos[1];

        if (!(150.0f + v->lowerHeight <= t->pos[1]) || !(200.0f + height < t->pos[1])) {
            t->pos[1] += 5.0f;
        } else if (250.0f + v->lowerHeight <= t->pos[1]) {
            t->pos[1] -= 5.0f;
        }
    } else if (target) {
        if (!(200.0f + target->pos[1] < t->pos[1])) {
            t->pos[1] += 5.0f;
        } else if (300.0f + target->pos[1] <= t->pos[1]) {
            t->pos[1] -= 5.0f;
        }
    }
}
