#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

extern f32 D_0074E948[];
extern f32 D_2491B0;
extern s32 D_24B128;
extern f32 D_00750850[];
extern s32 D_0048FFF8[];
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
void func_006F1D20(ActorF2 *a);
void func_006F5440(ActorF2 *a);
void func_006F7030(ActorF2 *a, s32 act, s32 step);
void func_006F7500(ActorF2 *a, s32 motion, f32 start);
void func_006F76E0(f32 *p, f32 x, f32 y, f32 z);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
s32 func_00346C50(const f32 *a, const f32 *b);
void func_0070D990(ActorF2 *a);
void func_0070DE40(ActorF2 *a, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);

/* Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first collision grid. */
s8 func_007025B0(ActorF2 *a, ActorF2 *b) {
    Vec3 from;
    s32 hit;

    from = *(Vec3 *)a->pos;
    from.y += 20.0f;
    switch (b->type) {
    case 0:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    default:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    }
}

/* Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first collision grid. */
s8 func_00708A50(ActorF2 *a, ActorF2 *b) {
    Vec3 from;
    s32 hit;

    from = *(Vec3 *)a->pos;
    from.y += 20.0f;
    switch (b->type) {
    case 0:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    default:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    }
}

/* Remembers the actor's action and step, then picks its new step from the global flags and the distance to a fixed point and starts action 1. */
void func_006F1C10(ActorF2 *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    if (D_0048FFF8[0] & 0x200000) {
        a->act[1] = 2;
    } else if (func_00615C30(D_0074E948, a->pos, 70.0f) != 0) {
        a->act[1] = 0;
    } else {
        a->act[1] = 1;
    }
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    func_006F1D20(a);
    a->unkC54 = 1;
}

/* Moves the actor by the vectors at 0xD18 and 0xCC, then, when its animation tracks end, turns it half a circle and starts the next motion. */
void func_006F5390(ActorF2 *a) {
    func_003404F0(a->pos, a->pos, &a->unkD18);
    func_003404F0(&a->unkD18, &a->unkD18, (f32 *)&a->unkCC);
    func_006F5440(a);
    if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        a->rot[1] = a->rot[1] + 0x7FFF + 1;
        func_006F7500(a, 7, 20.0f);
        activate_actor_animation_track_banks(a);
        func_006F7030(a, 1, 8);
    }
}

/* Moves the actor by the vectors at 0xD18 and 0xCC and turns it by its yaw step; when the step count at 0xE runs out, it clears the turn, resets both vectors and starts motion 12. */
void func_006F52C0(ActorF2 *a) {
    s16 steps;

    tick_actor_animation_tracks_candidate(a, 1.0f);
    func_003404F0(a->pos, a->pos, &a->unkD18);
    func_003404F0(&a->unkD18, &a->unkD18, (f32 *)&a->unkCC);
    func_006F5440(a);
    a->rot[0] = a->rot[0] + a->unk98;
    steps = a->unkE - 1;
    a->unkE = steps;
    if (steps <= 0) {
        a->act[2]++;
        a->rot[0] = 0;
        func_006F76E0((f32 *)&a->unkCC, 0.0f, D_2491B0, 0.0f);
        func_006F76E0(&a->unkD18, 0.0f, 0.0f, 0.0f);
        func_006F7500(a, 12, 0.0f);
        activate_actor_animation_track_banks(a);
    }
}

/* Sends the actor to func_0070D990 when nothing is queued or it is within 500 units of the fixed point; otherwise starts step 4 when the point is within a quarter turn ahead of its heading, else step 5. */
void func_0070DD70(ActorF2 *a) {
    s16 diff;

    if (D_24B128 <= 0) {
        func_0070D990(a);
        return;
    }
    if (flvecCalcDistance(a->pos, D_00750850) <= 500.0f) {
        func_0070D990(a);
        return;
    }
    diff = (s16)func_00346C50(a->pos, D_00750850) - a->rot[1];
    if (diff >= -0x4000 && diff < 0x4001) {
        func_0070DE40(a, 1, 4);
        return;
    }
    func_0070DE40(a, 1, 5);
}
