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

void Enemy41_StartMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void Enemy41_StartMotionB(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 Geom_HeadingTo(const f32 *a, const f32 *b);
s32 Enemy_IsInView(Actor *a, f32 *pos, s32 range);
void Enemy_ResetShapesAndDecide(ActorF2 *a);
void Actor_ClearTrackRestartMarks(Actor *a);

/* The once-a-frame update of File 2's enemy type 63 (not identified yet; its entry in the update list by enemy type,
   update_slots_f2.c). Nothing can hit it and it is never put on the floor. It runs the function of its current action
   (from its action list, D_00720090), then moves as far as its animation carries it (its root motion), unless that
   action said not to this frame (skipRootMotion).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_UpdateByTable(Thing *t) {
    /* for this frame: walls do not stop it, it keeps its height, nothing can hit it, flag 0x10 (not known yet) */
    t->moveFlags = 0x17;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 0;
    D_00720090[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        Actor_ApplyScaledRootMove(t);
    }
}

/* Starts a monster's animation again from the right place: in action 4, step 4 (one step of its "dead" action) it is
   animation 0x16 of its set from its 350th animation frame; otherwise animation 0 from the start. Its callers are not
   in C yet, so when it runs is not shown here.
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

/* A monster turns round to walk back the way it came (entry 1 of the step list D_0074FF60, for a File 2 monster family
   not identified yet; its animations start through Enemy41_StartMotion, which keeps a playing animation going). Runs
   every frame while the turn lasts.
   Pieces (act[2]): 0xFF or 0 start its first turning animation (animation 8 of its set); 0xFF also sets the online
   event code to send the other players' machines (tellOthers, the byte unkC54) to 0x3C. 1 plays it to its end. 2 waits
   one frame, turns it half round at once (0x8000 of the full turn 0x10000) and starts the second turning animation (9)
   from its 4th animation frame. 3 plays that to its end. 4 waits one frame and goes back to its normal moves (action 1,
   step 0), starting its animation 5 unless the animation number it keeps (unk1F2) is 0x6E.
   Name: worked out from what it does. How it differs from Enemy_TurnAroundAndWait: the last wait is one frame, not 1
   second, and it ends back in action 1.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TurnAroundAndReturn(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        Enemy41_StartMotion(a, 8, 0, 0.0f, 10.0f);
        a->unkC54 = 0x3C;
        break;
    case 0:
        a->act[2] = 1;
        Enemy41_StartMotion(a, 8, 0, 0.0f, 10.0f);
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
            Enemy41_StartMotion(a, 9, 0, 4.0f, 0.0f);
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
                Enemy41_StartMotion(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* The same monster family turns on the spot to face a point it keeps (unkC60; what sets it is not known yet). Entry 2
   of the step list D_0074FF60. Runs every frame while it turns. Piece 0 picks the shorter way round and starts the
   turning animation (animation 6 of its set to the left, 7 to the right) at one degree (0xB6) times gFrameStep a frame:
   2 degrees a frame at 30 a second, 60 degrees a second. Piece 1 keeps turning until the point is within about 10
   degrees (0x71C) of where it faces (Enemy_IsInView), then goes back to its normal moves (action 1, step 0, piece 1),
   starting its animation 5 unless the animation number it keeps (unk1F2) is 0x6E.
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
            Enemy41_StartMotion(a, 6, 0, 0.0f, 10.0f);
        } else {
            a->unk9A = gFrameStep * 0xB6;
            Enemy41_StartMotion(a, 7, 0, 0.0f, 10.0f);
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
                Enemy41_StartMotion(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* A second File 2 monster family's turn round (entry 1 of the step list D_00750140; not identified yet; its animations
   start through Enemy41_StartMotionB). The same pieces as Enemy_TurnAroundAndReturn up to piece 3; then it waits 1
   second (60 divided by gFrameStep: 30 frames at 30 a second) and lets Enemy_ResetShapesAndDecide choose what it does
   next. Runs every frame while the turn lasts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_TurnAroundAndWait(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        Enemy41_StartMotionB(a, 8, 0, 0.0f, 10.0f);
        a->unkC54 = 0x3C;
        break;
    case 0:
        a->act[2] = 1;
        Enemy41_StartMotionB(a, 8, 0, 0.0f, 10.0f);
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
            Enemy41_StartMotionB(a, 9, 0, 4.0f, 0.0f);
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

/* The same turn to face a point as Enemy_TurnToward, for the second monster family (entry 2 of the step list
   D_00750140): its animations start through Enemy41_StartMotionB, and at the end it starts its animation 3 instead of
   5. Runs every frame while it turns.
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
            Enemy41_StartMotionB(a, 6, 0, 0.0f, 10.0f);
        } else {
            a->unk9A = gFrameStep * 0xB6;
            Enemy41_StartMotionB(a, 7, 0, 0.0f, 10.0f);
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
                Enemy41_StartMotionB(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}
