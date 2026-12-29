/* FILE 2 ONLY | game > player > player_sight_and_velocity_moves_f2.c */
/* File 2's sight tests (is a wall between two actors?) and the steps that move a monster by a velocity and an
   acceleration (the crow's take-off pieces). Distances are in game units; angles are 0x10000 to a full turn; frames
   are 30 a second. */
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

/* Answers whether a wall stands between two actors: 1 when the straight line from 20 game units above actor a's feet to
   actor b's position is blocked by the room's walls (Coll_IsBlockedOnGrid0, which tests the line against the room's
   first grid of wall pieces, for the kinds of wall that 0x20FFFF picks), else 0. Enemy type 41's chase and stalk
   steps use it to see whether they can see someone. Players and others are tested the same way: the original has two
   cases that do the same thing. */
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

/* The same sight test as Actor_IsLineBlocked, a second copy in the program: 1 when the line from 20 game units above
   actor a to actor b is blocked by the room's walls, else 0. The second copies of enemy type 41's chase and stalk steps
   use it. */
s8 Actor_IsLineBlockedB(ActorF2 *a, ActorF2 *b) {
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

/* Piece 5 of the crow's take-off step (step 0xE, func_006F4D40), once a frame: moves the crow by its speed this frame
   (its velocity, fallVel, in game units a frame) and changes the velocity by its acceleration (accel, the
   change each frame), then checks the floor under it (Actor_CheckSpecialFloor). When the animation ends, it turns
   the crow half round (0x8000, half of a full turn of 0x10000), blends into animation 7 over 20 animation frames and
   puts it into action 1, step 8. */
void Crow_TakeOffEnd(ActorF2 *a) {
    Vec3_Add(a->pos, a->pos, a->fallVel);
    Vec3_Add(a->fallVel, a->fallVel, a->accel);
    Actor_CheckSpecialFloor(a);
    if (Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
        /* half round. match: (kept this way to rebuild the original exactly) 0x7FFF + 1 rather than 0x8000, which
           builds one more machine instruction. */
        a->rot[1] = a->rot[1] + 0x7FFF + 1;
        Enemy_SetMotion((Thing *)a, 7, 20.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_EnterActionStep(a, 1, 8);
    }
}

/* Piece 4 of the crow's take-off step (step 0xE, func_006F4D40), once a frame: plays the animation on, moves the crow
   by its velocity and changes the velocity by its acceleration, checks the floor, and tips it forward by its pitch
   step (pitchStep, the turn up or down it adds each frame). When its timer runs out (timer1, counted in frames at 30 a
   second), it goes on to the next piece: levels the crow, stops it, sets its acceleration straight up to the fixed
   amount D_2491B0 (game units a frame, each frame) and starts animation 12 of its set. */
void Crow_TakeOffPitch(ActorF2 *a) {
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    Vec3_Add(a->pos, a->pos, a->fallVel);
    Vec3_Add(a->fallVel, a->fallVel, a->accel);
    Actor_CheckSpecialFloor(a);
    a->rot[0] += a->pitchStep;
    if (--a->timer1 <= 0) {
        a->act[2]++; /* on to the next piece */
        a->rot[0] = 0;
        Vec3_Set(a->accel, 0.0f, D_2491B0, 0.0f);
        Vec3_Set(a->fallVel, 0.0f, 0.0f, 0.0f);
        Enemy_SetMotion((Thing *)a, 12, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
}

/* Picks how enemy type 44 heads for one fixed place of its room (kept in D_00750850; which room is not known yet): when
   the room has no way points (the route points monsters walk between; gNavNodeCount counts them) or the monster is
   already within 500 game units of the place, it does something else (Enemy44_ChooseNextStep). Otherwise it starts
   action 1, step 4 when the place lies within a quarter turn (0x4000) either side of the way it faces, else step 5
   (Enemy44_SetAction starts the step; what steps 4 and 5 look like is not known yet). Enemy44_ChooseStep calls it. */
void Enemy_ChooseApproachStep(ActorF2 *a) {
    s16 diff;

    if (gNavNodeCount <= 0) {
        Enemy44_ChooseNextStep(a);
        return;
    }
    if (flvecCalcDistance(a->pos, D_00750850) <= 500.0f) {
        Enemy44_ChooseNextStep(a);
        return;
    }
    diff = (s16)Geom_HeadingTo(a->pos, D_00750850) - a->rot[1];
    if (diff >= -0x4000 && diff < 0x4001) {
        Enemy44_SetAction(a, 1, 4);
        return;
    }
    Enemy44_SetAction(a, 1, 5);
}
