/* FILE 2 ONLY | game > player > player_sight_and_velocity_moves_f2.c */
/* GAME.BIN, File 2: sight tests and the moves of an actor with a velocity and an acceleration. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "vu0.h"
#include "hit_shapes_decls.h"
#include "game_player_f2_decls.h"
#include "sight_and_velocity_moves_f2_decls.h"
#include "enums/actor_type.h"
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
s8 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorF2 *a);

/* Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first
   collision grid.
   File 2 only. */
s8 Actor_IsLineBlocked(ActorF2 *a, ActorF2 *b) {
    Vec3 from;
    s32 hit;

    from = *(Vec3 *)a->pos;
    from.y += 20.0f;
    switch (b->type) {
    case ACTOR_TYPE_PLAYER:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    default:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    }
}

/* Returns whether the straight path from a point 20 units above the actor to the other actor is blocked on the first
   collision grid.
   File 2 only. */
s8 func_00708A50(ActorF2 *a, ActorF2 *b) {
    Vec3 from;
    s32 hit;

    from = *(Vec3 *)a->pos;
    from.y += 20.0f;
    switch (b->type) {
    case ACTOR_TYPE_PLAYER:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    default:
        return Coll_IsBlockedOnGrid0(&from.x, b->pos, 0x20FFFF, 0, &hit);
    }
}

/* Moves the actor by its velocity (0xD18) and the velocity by its acceleration (0xCC); when the animation ends, turns
   it half a circle and starts the next motion.
   File 2 only. */
void Enemy_StepKnockedBack(ActorF2 *a) {
    Vec3_Add(a->pos, a->pos, &a->unkD18);
    Vec3_Add(&a->unkD18, &a->unkD18, (f32 *)&a->unkCC);
    Actor_CheckSpecialFloor(a);
    if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: adding 0x8000 in one
           step takes 1 instruction more. */
        a->rot[1] = a->rot[1] + 0x7FFF + 1;
        Enemy_SetMotion((Thing *)a, 7, 20.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_EnterActionStep(a, 1, 8);
    }
}

/* Moves the actor by its velocity (0xD18) and the velocity by its acceleration (0xCC) and tips it by its pitch step;
   when the count at 0xE runs out it levels the actor, sets new vectors and starts motion 12.
   File 2 only. */
void Enemy_StepThrown(ActorF2 *a) {
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    Vec3_Add(a->pos, a->pos, &a->unkD18);
    Vec3_Add(&a->unkD18, &a->unkD18, (f32 *)&a->unkCC);
    Actor_CheckSpecialFloor(a);
    a->rot[0] += a->unk98;
    if (--a->timer1 <= 0) {
        a->act[2]++; /* on to the next piece */
        a->rot[0] = 0;
        Vec3_Set((f32 *)&a->unkCC, 0.0f, D_2491B0, 0.0f);
        Vec3_Set(&a->unkD18, 0.0f, 0.0f, 0.0f);
        Enemy_SetMotion((Thing *)a, 12, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
}

/* Sends the actor to func_0070D990 when gNavNodeCount is not above 0 or it is within 500 units of the fixed point;
   otherwise
   starts step 4 when the point is within a quarter turn ahead of its heading, else step 5.
   File 2 only. */
void Enemy_ChooseApproachStep(ActorF2 *a) {
    s16 diff;

    if (gNavNodeCount <= 0) {
        func_0070D990(a);
        return;
    }
    if (flvecCalcDistance(a->pos, D_00750850) <= 500.0f) {
        func_0070D990(a);
        return;
    }
    diff = (s16)Geom_HeadingTo(a->pos, D_00750850) - a->rot[1];
    if (diff >= -0x4000 && diff < 0x4001) {
        func_0070DE40(a, 1, 4);
        return;
    }
    func_0070DE40(a, 1, 5);
}
