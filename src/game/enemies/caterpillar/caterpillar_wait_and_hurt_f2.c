/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_wait_and_hurt_f2.c */
/* The giant caterpillar (enemy type 10), File 2's own: two waiting steps, the hurt action, and the tests for a wall
   in the way and for which machine runs it.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "job.h"
#include "enemy_f2_steps.h"
#include "game_enemies_caterpillar_decls.h"
#include "enums/act_caterpillar.h"

extern u8 gFrameStep;
void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_RunHitReaction();
void or_primary_motion_track_flags_82(ActorF2 *a);
void Actor_ClearTrackRestartMarks(Actor *a);
s16 Enemy_RollWaitByDifficulty(ActorF2 *a, u8 row);

extern s32 gCaterpillarAttacker;

extern Thing *gCaterpillarTarget;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 Caterpillar_IsRoomOwner(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

/* Action 1, step 7: the caterpillar waits two seconds in motion 3, then rears up (motion 4) and picks its next move.
   The rear-up ends early when a player comes within 400 game units once it is past frame 34. Its next move comes
   from Caterpillar_ChooseNextF2.

   When the game runs it: every frame of the step. In: a, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_WaitThenRaise(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    default:
        return;
    case 0xFF:
    case 0:
        /* Motion 3 (unless it is playing), a two-second timer, and the message 0x3B when the step is new. */
        if (gCaterpillarChaseMotion[0] != a->unk1F2) {
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(a);
            Caterpillar_SetMotion(a, 3, 0, 0.0f, 10.0f);
        } else {
            Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        }
        a->timer0 = 0x78 / gFrameStep;
        if (a->act[2] == 0xFF) {
            a->tellOthers = 0x3B;
        }
        a->act[2] = 1;
        break;
    case 1:
        /* Wait; then rear up. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        left = a->timer0 - 1;
        a->timer0 = left;
        if (left <= 0) {
            a->act[2]++; /* on to the next piece */
            a->contactFlags |= 1;
            Caterpillar_SetMotion(a, 4, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        break;
    case 2:
        /* When the rear-up ends, or a player is near, pick the next move. */
        if (Actor_AdvanceMotionTracks(a, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(a, 34.0f) != 0) {
            Caterpillar_ChooseNextF2(a, 0);
        }
        break;
    }
}

/* The caterpillar idles (motion 0) for a second, then picks its next move. When it was idling already (animation
   0x64 or 0x65) the idle goes on from frame 58; else it eases in over 20 frames and waits 58 60ths of a second longer
   (0x3A / gFrameStep: 29 frames, about 1 second, at the game's 30 a second).

   When the game runs it: every frame of an idle; no C code calls it (its caller is game code not turned into C yet).
   In: a, the caterpillar. Out: nothing. Starting at 0xFF also tells the other players (message 0x3D); starting at 0
   does not set the timer. Each frame it sets a mark of the caterpillar's (unkD89) to 1; what reads it is not known
   yet. Its next move comes from Caterpillar_ChooseNextF2.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_WaitBeforeNextMove(ActorF2 *a) {
    u8 ticks;
    s16 left;
    f32 start;
    f32 blend;

    a->unkD89 = 1;
    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        a->contactFlags |= 1;
        ticks = gFrameStep;
        a->timer1 = 0x3C / ticks;
        if (a->unk1F2 == 0x64 || a->unk1F2 == 0x65) {
            start = 58.0f;
            blend = 10.0f;
        } else {
            start = 0.0f;
            blend = 20.0f;
            a->timer1 += (s16)(0x3A / ticks);
        }
        Caterpillar_SetMotion(a, 0, 0, start, blend);
        a->tellOthers = 0x3D;
        break;
    case 0:
        a->act[2] = 1;
        a->contactFlags |= 1;
        if (a->unk1F2 == 0x64 || a->unk1F2 == 0x65) {
            start = 58.0f;
        } else {
            start = 0.0f;
        }
        Caterpillar_SetMotion(a, 0, 0, start, 10.0f);
        break;
    case 1:
        /* Idle until the timer runs out; then pick the next move. */
        D_24B1FC = Actor_AdvanceMotionTracks(a, 1.0f);
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Caterpillar_ChooseNextF2(a, 3);
        }
        break;
    }
}

/* Action 3 (hurt): marks its room record as hurt (the record's "dead" byte gets its 0x10 part, which the game sets
   while the set's wait timer runs), keeps who hit it, and runs the current hurt step from action 3's list of steps
   (in step_tables_f2.c), so the player sees it react to the hit or fall down.

   When the game runs it: every frame of the action. In: t, the caterpillar. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    gCaterpillarAttacker = FIELD(t, s32, 0x11C);
    jtbl_0073C660[t->act[1]](t);
}

/* Action 3, steps 1 and 2: the caterpillar reacts to a hit (motion 0x16). When the reaction ends it may head for the
   nearest route point (action 1, step 5) when a switch of the caterpillar's (unkD85) is on and
   Caterpillar_SetGoalToNearestNode finds one; it then notes its health less 1200 as a mark to compare with later
   (unkD7A; what compares it is code not in C yet, so why 1200 is not known yet). Otherwise it picks its next move
   (Caterpillar_ChooseNextF2).

   When the game runs it: every frame of the step. In: a, the caterpillar. Out: nothing. Piece 0 answers the hit
   first; a start at piece 0xFF tells the other players (message 0x3E). When its enemyFlags has 0x20 ("it has turned
   on someone who hit it") it tells the other players (message 0x58) as it ends.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_ReactToHit(ActorF2 *a) {
    switch (a->act[2]) {
    case 0:
        Enemy_RunHitReaction(a, a->kind); /* the hit's own reaction */
        /* runs straight on into piece 0xFF */
    case 0xFF:
        /* Start the reaction (motion 0x1A in step 3, which this function is not listed for), and roll a wait. */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        if (a->act[1] == 3) {
            Caterpillar_SetMotion(a, 0x1A, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        } else {
            Caterpillar_SetMotion(a, 0x16, 0, 0.0f, 5.0f);
            Actor_ClearTrackRestartMarks(&a->actor);
        }
        if (a->act[2] == 0xFF) {
            a->tellOthers = 0x3E;
        }
        a->act[2] = 1;
        a->timer2 = Enemy_RollWaitByDifficulty(a, a->unkC47);
        break;
    case 1:
        /* At the reaction's end mark: head for the nearest route point, or pick the next move. */
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (a->unk1F1 & 0x40) {
            if (a->unkD85 != 0 && Caterpillar_SetGoalToNearestNode(a, a->unkD87) != 0) {
                a->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
                a->act[1] = 5;
                a->act[2] = 0xFF;
                a->act[3] = 0;
                *(Vec3 *)a->goalPos = *(Vec3 *)((ActorAltF2 *)a)->unkD30;
                a->unkD7A = a->hp - 0x4B0;
            } else {
                if (a->enemyFlags & 0x20) {
                    a->tellOthers = 0x58;
                }
                Caterpillar_ChooseNextF2(a, 0);
            }
        }
        break;
    }
}

/* Whether a wall stands between the caterpillar and its target. It tests only the room's first collision grid (grid
   0: the room's walls are kept in grids, flat maps of the room). Caterpillar_ChaseTarget asks every frame it steers.

   In: t, the caterpillar. Out: 1 when blocked, else 0.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Caterpillar_IsPathBlocked(Thing *t) {
    s32 hit;

    return Coll_IsBlockedOnGrid0(t->pos, gCaterpillarTarget->pos, 0x20FFFF, 0, &hit) != 0;
}

/* Online, one machine runs each enemy and the others copy it. On a machine that does not run this caterpillar, this
   puts it in action 5 (wait) for 2, 3 or 5 seconds (from a small table of times in the game's data, D_249FC8) and
   answers 1; on the machine that runs it, it answers 0. The choosers and the chase call it before they choose.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Caterpillar_WaitIfNotRoomOwner(Thing *t) {
    if ((u8)Caterpillar_IsRoomOwner(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_249FC8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Whether this machine runs the caterpillar (Enemy_IsRunByThisMachine). Online, one machine runs each enemy and the
   others copy it; "room owner" in the name is that machine. Several caterpillar steps ask before they act.

   In: t, the caterpillar. Out: 1 when it does.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Caterpillar_IsRoomOwner(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}
