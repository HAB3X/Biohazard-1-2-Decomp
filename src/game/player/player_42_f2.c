/* FILE 2 ONLY | game > player > player_42_f2.c */
/* File 2: enemy type 63's per-frame update and the turning steps of two monster families (turn round, turn to face a
   point). Angles are 0x10000 to a full turn; frames are 30 a second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy_f2_steps.h"
#include "severed_arms.h"
#include "enemy_update.h"

extern void (*D_00720090[])(Thing *);
void Actor_ApplyScaledRootMove(Thing *t);

void func_00701F10(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00708360(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 Geom_HeadingTo(const f32 *a, const f32 *b);
s32 Enemy_IsInView(Actor *a, f32 *pos, s32 range);
void Enemy_ResetShapesAndDecide(ActorF2 *a);
void Actor_ClearTrackRestartMarks(Actor *a);

/* The per-frame update of enemy type 63 (File 2's update table, update_slots_f2.c): it is never hit and never put on
   the floor; it runs the step of its action from D_00720090, then moves by its animation's root motion unless the step
   said not to (skipRootMotion).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_UpdateByTable(Thing *t) {
    t->moveFlags = 0x17;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 0;
    D_00720090[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        Actor_ApplyScaledRootMove(t);
    }
}

/* Starts an enemy's animation again: in action 4, step 4, motion 0x16 from frame 350; else motion 0 from the start. Its
   callers are not in C yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_RestartMotion(Thing *t) {
    if (t->act[0] == 4 && t->act[1] == 4) {
        Enemy_StartMotionF2(t, 0x16, 350.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    } else {
        Enemy_StartMotionF2(t, 0, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* A monster's turn round (entry 1 of D_0074FF60, for one monster family that starts motions through
   func_00701F10). Pieces: 0xFF or 0 start motion 8 (0xFF also sets unkC54 to 60); 1 plays it to its end; 2 waits one
   frame, turns half round (0x8000 of a full 0x10000) and starts motion 9 from frame 4; 3 plays it to its end; 4 waits
   one frame and goes back to moving about (action 1, step 0), starting motion 5 unless unk1F2 is 0x6E.
   Name: worked out from what it does. How it differs from Enemy_TurnAroundAndWait: the last wait is one frame, not 1
   second, and it ends back in action 1.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TurnAroundAndReturn(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00701F10(a, 8, 0, 0.0f, 10.0f);
        a->unkC54 = 0x3C;
        break;
    case 0:
        a->act[2] = 1;
        func_00701F10(a, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = 1;
        }
        break;
    case 2:
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left < 4) {
            a->act[2]++; /* on to the next piece */
            a->rot[1] ^= -0x8000;
            func_00701F10(a, 9, 0, 4.0f, 0.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = 1;
        }
        break;
    case 4:
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left <= 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00701F10(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* A monster turns on the spot to face the point unkC60 (entry 2 of D_0074FF60). Piece 0 picks the shorter way and
   starts the turn animation (motion 6 left, 7 right) at 2 degrees a frame (0xB6, one degree, times gFrameStep, which is
   2 at 30 frames a second). Piece 1 keeps turning until the point is within 0x71C (10 degrees) of its view
   (Enemy_IsInView), then goes back to moving about (action 1, step 0, piece 1), starting motion 5 unless unk1F2 is
   0x6E.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TurnToward(ActorF2 *a) {
    u32 target;
    u32 cur;

    switch (a->act[2]) {
    default:
        return;
    case 0:
    case 0xFF:
        a->act[2] = 1;
        target = Geom_HeadingTo(a->pos, a->unkC60) & 0xFFFF;
        cur = (u16)a->rot[1];
        if (target < cur) {
            target += 0x10000;
        }
        target -= cur;
        if (target > 0x8000U) {
            a->unk9A = -(gFrameStep * 0xB6);
            func_00701F10(a, 6, 0, 0.0f, 10.0f);
        } else {
            a->unk9A = gFrameStep * 0xB6;
            func_00701F10(a, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        a->rot[1] = a->rot[1] + a->unk9A;
        if (Enemy_IsInView(&a->actor, a->unkC60, 0x71C) != 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00701F10(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Another monster's turn round (entry 1 of D_00750140; motions through func_00708360). The same pieces as
   Enemy_TurnAroundAndReturn up to piece 3; then it waits 1 second (60 divided by gFrameStep: 30 frames at 30 a second)
   and hands over to Enemy_ResetShapesAndDecide.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TurnAroundAndWait(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00708360(a, 8, 0, 0.0f, 10.0f);
        a->unkC54 = 0x3C;
        break;
    case 0:
        a->act[2] = 1;
        func_00708360(a, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = 1;
        }
        break;
    case 2:
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left < 4) {
            a->act[2]++; /* on to the next piece */
            a->rot[1] ^= -0x8000;
            func_00708360(a, 9, 0, 4.0f, 0.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = 0x3C / gFrameStep;
        }
        break;
    case 4:
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left <= 0) {
            Enemy_ResetShapesAndDecide(a);
        }
        break;
    }
}

/* The same turn as Enemy_TurnToward for the other monster (entry 2 of D_00750140): motions through func_00708360, and
   it ends with motion 3 instead of 5.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TurnTowardB(ActorF2 *a) {
    u32 target;
    u32 cur;

    switch (a->act[2]) {
    default:
        return;
    case 0:
    case 0xFF:
        a->act[2] = 1;
        target = Geom_HeadingTo(a->pos, a->unkC60) & 0xFFFF;
        cur = (u16)a->rot[1];
        if (target < cur) {
            target += 0x10000;
        }
        target -= cur;
        if (target > 0x8000U) {
            a->unk9A = -(gFrameStep * 0xB6);
            func_00708360(a, 6, 0, 0.0f, 10.0f);
        } else {
            a->unk9A = gFrameStep * 0xB6;
            func_00708360(a, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        a->rot[1] = a->rot[1] + a->unk9A;
        if (Enemy_IsInView(&a->actor, a->unkC60, 0x71C) != 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00708360(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}
