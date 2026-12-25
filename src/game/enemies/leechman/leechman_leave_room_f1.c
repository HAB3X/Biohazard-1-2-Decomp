/* FILE 1 ONLY | game > enemies > leechman > leechman_leave_room_f1.c */
/* The Leech Man (enemy type 27), File 1: turning while idle, leaving its room, reaching to grab, the timers each step
   starts with, and the room's points where it comes out and leaves.

   The list of its actions and steps, and the words used, are at the top of leechman_steps_f1.c.

   Games: File 1 only.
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
#include "talkcond.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "enemy_ai.h"
#include "game_enemies_leechman_decls.h"
#include "game_enemies_leechman_types.h"
#include "partner_ai_file2.h"
#include "enums/act_leechman.h"

s8 Leechman_FindNearestRoomPoint(DrawObjFull *o, f32 *point);
void EnemySet_RecordRoomChangeAndTell(DrawObjFull *o, s32 a, s32 b);
s8 Room_StartPairCurveOnce(s8 room, s8 other);
void Leechman_PlayMotion(DrawObjFull *o, s32 motion,
                                                                                       f32 start);
void Leechman_StartAction(DrawObjFull *o, s32 act, s32 step);
void Sound_StartFromBank(DrawObjFull *o, s32 a, s32 b);
s32 Enemy_TakeTouchedAsTarget(DrawObjFull *o);
void Leechman_ChooseAction(DrawObjFull *o);
s32 Leechman_FindTargetOrItem(DrawObjFull *o);
void Leechman_ChooseIdleStep(DrawObjFull *o);
void Leechman_NoticeTarget(DrawObjFull *o);

/* Eight waits, in loops of the standing animation, for the standing step; Leechman_SetStepTimers picks one at random:
   one loop, or two one time in four. */
Delays8 D_006D7020 = { { 1, 1, 1, 1, 1, 1, 2, 2 } };
s16 Enemy_RollWaitByDifficulty(Thing *t, u8 p);
void Leechman_RollTurnSide(Actor *t);

/* Action 1, step 2: the Leech Man turns on the spot while idle.

   What the player sees: the Leech Man slowly turns round, to the left or the right, until it gets bored or notices
   someone or an item.
   When the game runs it: once a frame while the Leech Man is in action 1, step 2.
   In: o, the Leech Man. act[3] says which way: Leechman_RollTurnSide picked it at random when the step started.
   Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_TurnWhileIdleStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* Piece 0: the turn for each frame is 273 a 60th of a second (273 x gFrameStep: about 3 degrees a frame in
           play). Motions 8 and 7 are its two turning animations, one for each way. */
        if (o->act[3] != 0) {
            ((Thing *)o)->turnStep = gFrameStep * 273;
            Leechman_PlayMotion(o, 8, 0.0f);
        } else {
            ((Thing *)o)->turnStep = gFrameStep * -273;
            Leechman_PlayMotion(o, 7, 0.0f);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: turn. When the wait is over, pick another idle step; otherwise look for a target or an item, and
           react to one found. */
        o->rot[1] += ((Thing *)o)->turnStep;
        if (--o->timer1 < 0) {
            Leechman_ChooseIdleStep(o);
        } else if (Leechman_FindTargetOrItem(o) != 0) {
            Leechman_NoticeTarget(o);
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 12: the Leech Man leaves its room.

   What the player sees: at one of the room's Leech Man points, the Leech Man plays its leaving motion and is gone; the
   room's effect at that point plays as it goes.
   When the game runs it: once a frame while the Leech Man is in action 1, step 12.
   In: o, the Leech Man. Out: nothing; at the end it is hidden (action 5, step 0) and its record says it is in room
   0x23 (35). No room of The Hive has that number (the Leech Man code looks at rooms 1 to 34), so it is nowhere until
   it is sent into a room again.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_LeaveRoomStep(DrawObjFull *o) {
    Thing *t = (Thing *)o; /* the same Leech Man, as an enemy record */
    Leechman *v = (Leechman *)o; /* and seen as its own part of the record */

    o->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it (0xFF never counts down) */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->unkC37 = 0; /* its attack note is cleared (see Leechman_RunAction1) */
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* Piece 0: start the leaving motion (6), and put the Leech Man exactly on the nearest of the room's points. */
        Leechman_PlayMotion(o, 6, 0.0f);
        o->act[3] = Leechman_FindNearestRoomPoint(o, &v->pointPos.x);
        *(Vec3 *)o->pos = v->pointPos;
        break;
    case 1:
        /* Piece 1: when the motion ends: clear the time spent here, write "in room 0x23" into its record, tell the
           other players' machines that it moved to another room (message 0x33), and hide (action 5, step 0). */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            v->chaseTime = 0;
            EnemySet_RecordRoomChangeAndTell(o, 0x23, 0x33);
            Leechman_StartAction(o, 5, 0);
        }
        /* At frame 64 of the motion, start the room's effect for that point. */
        if (Motion_PassesFrame(o, 0, 64.0f, 1.0f) != 0) {
            Room_StartPairCurveOnce((s8)o->room, (s8)o->act[3]);
        }
        break;
    }
}

/* Action 2, step 1: the Leech Man reaches out to grab its target.

   What the player sees: the Leech Man lunges with a sound, turning towards you. If it gets hold, the grab begins; if it
   misses, it chooses what to do next.
   When the game runs it: once a frame while the Leech Man is in action 2, step 1. Nothing happens without a target.
   In: o, the Leech Man. Out: nothing; on a catch it goes to step 2 or 3 (the two grabs in leechman_grabs_f1.c).

   The pieces, by the number in o->act[2]: 0 start the reach; 1 turn towards the target until the reach ends or the
   victim is caught.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_GrabAttackStep(DrawObjFull *o) {
    Thing *t = (Thing *)o; /* the same Leech Man, as an enemy record */

    if (t->target != NULL) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++; /* on to the next piece */
            /* Piece 0: start the reaching motion (0xE); no answer from a victim yet; contact flag 1 off, so touching
               someone counts; the reach's sound (0x4C). */
            Leechman_PlayMotion(o, 0xE, 0.0f);
            t->grabAnswer = 0;
            t->contactFlags &= 0xFE;
            Sound_StartFromBank(o, 0x4C, 1);
            break;
        case 1:
            /* Piece 1: turn towards the target, at most its fast turning speed a frame (turnSpeed2: 0x71C, 10
               degrees). */
            o->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
            /* The motion ended without a catch: contact flag back on, and choose the next action. */
            if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
                t->contactFlags |= 1;
                Leechman_ChooseAction(o);
                break;
            }
            /* The victim answered "caught" (1) and can be taken as the target: the catch's sound (0xE), then the
               grab: step 2 (motions 15 to 18) when hitWhere is 0, else step 3 (motions 19 to 22). The victim's side
               writes hitWhere here; what each value stands for is not known yet. */
            if (t->grabAnswer == 1 && Enemy_TakeTouchedAsTarget(o) != 0) {
                request_spatial_actor_sound_bank12(o, 0xE, 0);
                if (t->hitWhere == 0) {
                    Leechman_StartAction(o, 2, 2);
                    break;
                }
                Leechman_StartAction(o, 2, 3);
            }
            break;
        }
    }
}

/* Sets the timers of the step the Leech Man is starting.

   What the player sees: the Leech Man spends a random time in each calm step, so it does not act like clockwork.
   When the game runs it: every time the Leech Man starts a step.
   In: t, the Leech Man. Out: nothing; its timer is set, and for the idle turn the side is rolled.

   The waits (60 ticks are one second):
      action 1, step 0 (standing)             1 or 2 loops of the animation (D_006D7020)
      steps 2, 4 and 7 (turn, wait, lunge)    30 to 89 ticks
      step 5 (chase)                          120 to 299 ticks
      step 3 (walk about)                     300 to 599 ticks
      action 4, steps 0, 2, 4 and 6 (lying)   a wait that depends on the difficulty
      anything else                           none

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_SetStepTimers(Thing *t) {
    Delays8 tbl; /* a copy of the table of standing waits */

    t->timer1 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            tbl = D_006D7020;
            t->timer1 = tbl.v[random_number(1) & 7];
            break;
        case 2:
        case 4:
        case 7:
            t->timer1 = (random_number(1) % 60 + 30) / gFrameStep;
            break;
        case 5:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 3:
            t->timer1 = (random_number(1) % 300 + 300) / gFrameStep;
            break;
        }
        break;
    case LEECHMAN_ACT_DOWN:
        if (t->act[1] < 8) {
            /* unkC2A picks the row of waits (set by its room; what each row is not known yet). */
            if ((t->act[1] & 1) == 0) {
                t->timer1 = Enemy_RollWaitByDifficulty(t, t->unkC2A);
            }
        }
        break;
    }
    Leechman_RollTurnSide(&t->actor); /* for the idle turn (step 2), roll which way */
}

/* Finds the room's Leech Man point nearest to the Leech Man.

   When the game runs it: when the Leech Man leaves a room or walks to a point.
   In: o, the Leech Man; out, where to write the point's place (left-right, up-down, front-back).
   Out: the point's number, and its place in "out"; or -1 when the room is closed to this Leech Man, has no points, or
   none is within 10000 units.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 Leechman_FindNearestRoomPoint(DrawObjFull *o, f32 *out) {
    f32 dist; /* the distance to one point */
    f32 nearest = 10000; /* the nearest so far */
    s32 i;
    s32 best = -1; /* its number */
    f32 *points; /* the room's points, three numbers each */

    /* Closed rooms have no point for it. Code note: its group (Enemy.group) is read here through the second byte of
       motionSpeed, the same place in its record, so it rebuilds exactly. */
    if ((s8)Leechman_IsRoomClosed(*((u8 *)&o->motionSpeed + 1), o->room) != 0) {
        return -1;
    }
    points = gLeechmanRoomPoints[o->room];
    if (points == NULL) {
        return -1;
    }
    /* Try every point of the room and keep the nearest. */
    for (i = 0; i < gRoomLeechmanPointCounts[o->room]; i++) {
        dist = flvecCalcDistance(o->pos, points + i * 3);
        if (dist < nearest) {
            nearest = dist;
            best = i;
        }
    }
    if (best >= 0) {
        *(Vec3 *)out = *(Vec3 *)(gLeechmanRoomPoints[o->room] + best * 3);
    }
    return best;
}

extern s8 gCharacterCount; /* how many players are in the game */

/* The search for the nearest point to a place, written out where it is used. Written this way so it rebuilds the
   original exactly; the game plays the same. match: a macro and not a function: the original has the search written
   out in each case. */
#define KEEP_NEAREST_POINT(from)                                                                                       \
    for (k = 0; k < gRoomLeechmanPointCounts[at]; k++) { \
        f32 dist = flvecCalcDistance(from, points + k * 3);                                                            \
                                                                                                                       \
        if (dist < bestDist) {                                                                                         \
            bestDist = dist;                                                                                           \
            best = (u8)k;                                                                                              \
        }                                                                                                              \
    }

/* Picks the point of a room where a Leech Man comes out.

   What the player sees: the Leech Man turns up near what drew it: an item, or a player.
   When the game runs it: when a Leech Man is sent into a room.
   In: room, the room; mode, what to come out near:
        0, 1    the point nearest to an item of type 0x3200 lying in the room, carried by nobody and with item flag 1
                (what flag 1 marks is not known yet)
        2       the point nearest to a player in the room who is bleeding (status 2)
        3       the point nearest to any player in the room
        other   any point, at random
   Out: the point's number, or 255 when the room has no points or nothing of the kind asked for is there.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 Leechman_PickSpawnPoint(s32 room, s8 mode) {
    u8 best = 0xFF; /* the answer: 255 until a point is found */
    f32 bestDist = 10000; /* the nearest distance so far */
    f32 *points; /* the room's points */
    s32 at = (u8)room; /* the room, as a plain number */
    s8 k;
    s32 i;
    ItemSlot *it; /* an item */
    DrawObjFull *p; /* a player */

    points = gLeechmanRoomPoints[at];
    if (points == NULL) {
        return 0xFF;
    }
    switch (mode) {
    case 0:
    case 1:
        /* Go through all 256 items in play; KEEP_NEAREST_POINT keeps the room point nearest to each one that fits. */
        for (it = gRoomItems, i = 0; i < 256; i++, it++) {
            if (it->active != 0 && it->owner == 0 && (it->flags & 1) && (u8)it->room == (u8)room &&
                it->itemId == 0x3200) {
                KEEP_NEAREST_POINT(it->pos);
            }
        }
        break;
    case 2:
        for (p = gPlayers, i = 0; i < gCharacterCount; i++, p++) {
            if (p->active != 0 && p->room == at && (p->status & 2)) {
                KEEP_NEAREST_POINT(p->pos);
            }
        }
        break;
    case 3:
        for (p = gPlayers, i = 0; i < gCharacterCount; i++, p++) {
            if (p->active != 0 && p->room == at) {
                KEEP_NEAREST_POINT(p->pos);
            }
        }
        break;
    default:
        best = (random_number(1) % gRoomLeechmanPointCounts[at]) & 0xFF;
        break;
    }
    return best;
}
