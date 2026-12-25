// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_chase_f2.c */
/* The giant caterpillar (enemy type 10), File 2: crawling after its target. Times written as N / gFrameStep are N
   60ths of a second (gFrameStep is 2 at the game's 30 frames a second): 60 / gFrameStep is 1 second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "gamedecl.h"
#include "caterpillar_chase_f2.h"
#include "enums/act_caterpillar.h"

/* For the caterpillar of the first variant (def 0): it takes part in hits and collision again (its "left out"
   switch, contactFlags, cleared) and plays its sound 146 (0x92). Caterpillar_ChaseTarget calls it each time the chase
   starts or starts again. The name (ours) is loose: the caterpillar is already in view; what changes is that it can
   be hit and is heard again.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void show_itself(Thing *t) {
    if (t->def == 0) {
        t->contactFlags = 0;
        Sound_StartFromBank((DrawObjFull *)t, 0x92, 1);
    }
}

/* Starts its chase motion (motion 3, its crawl), or moves it on by one frame when it is playing already.
   Caterpillar_ChaseTarget calls it as the chase starts.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void start_crawl_motion(Thing *t) {
    if (gCaterpillarChaseMotion[0] != t->motionTracks[0].motion) {
        Caterpillar_SetMotion((ActorF2 *)t, 3, 0, 0.0f, 10.0f);
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

/* Stops the chase: piece 3 (slow down and rest), motion 4, and it is left out of hits and collision again (the "left
   out" switch, value 1 of contactFlags). Caterpillar_ChaseTarget calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void stop_crawling(Thing *t) {
    t->act[2] = 3;
    t->contactFlags |= 1;
    Caterpillar_SetMotion((ActorF2 *)t, 4, 0, 0.0f, 10.0f);
}

/* Goes on to the next point of its route to the target, with 10 seconds to reach it (600 60ths of a second, so 300
   frames at the game's 30 a second). Caterpillar_ChaseTarget calls it when it is within 50 game units of its goal.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void next_route_node(Thing *t) {
    t->node = t->nextNode;
    t->nextNode = Nav_NextPointInSight((u8 *)t, t->targetIndex, t->goalPos, gCaterpillarTarget->pos, t->pos);
    t->timer1 = 600 / gFrameStep;
}

/* How far the caterpillar is from its goal, in game units, measured across the floor (height left out). It keeps the
   two parts of the gap, across (D_24B1EC) and along the depth (D_24B1E8), in two words of the game's data on the way.
   Caterpillar_ChaseTarget calls it every frame it steers.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline f32 measure_goal_distance(Thing *t) {
    D_24B1EC = t->goalPos[0] - t->pos[0];
    D_24B1E8 = t->goalPos[2] - t->pos[2];
    return Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
}

/* When its goal is not ahead of its head (seen from the head bone, within 0xF1B8, about 340 degrees), it stops to
   turn round: piece 4, motion 7 or 8 by the side the goal is on, turning 0x555 (7.5 degrees) a frame. */
#define TURN_BACK_IF_BEHIND(bone)                                       \
    bone = *((ChaseModelBones *)t->model)->head;                        \
    from.x = bone.m[3][0];                                              \
    from.y = bone.m[3][1];                                              \
    from.z = bone.m[3][2];                                              \
    side = Enemy_GetViewSide((ActorD *)t, &from.x, t->goalPos, 0xF1B8); \
    if (!(side & 0x8000)) {                                             \
        t->act[2] = 4;                                                  \
        t->contactFlags |= 1;                                           \
        s->turnStep = 0x555;                                            \
        motion = (side & 1) == 0 ? 7 : 8;                               \
        or_primary_motion_track_flags_82((DrawObjFull *)t);             \
        Caterpillar_SetMotion((ActorF2 *)t, motion, 0, 0.0f, 10.0f);    \
        return;                                                         \
    }

/* Action 1, step 2: the caterpillar crawls after its target. It goes straight at the target while no wall stands
   between them, else from point to point of its route. It turns round when its goal gets behind it, and stops after
   5 seconds, or when the target is too near, out of its view, or no longer wanted.

   When the game runs it: every frame of the step. In: t, the caterpillar. Out: nothing.

   Step map (act[2]):
     first  when a sight test (Enemy_GetSideInView) finds the target in a 20-degree view within 400 game
            units, it attacks (Caterpillar_ChooseMoveFromTable2)
     0xFF   pick the route point toward the goal (none: pick another move, Caterpillar_ChooseNextF2), start
            the chase motion, turn round if needed, and tell the other players (message 0x3B)
     0      start the chase motion again after a turn, with a one-second timer
     1      chase: stop when interest is under 250, the target is within 100, or the goal is out of its 220-degree
            view; otherwise steer (the part after the switch)
     2      nothing
     3      slow its turn down and rest; then go back to action 1, step 1
     4, 5   the turn-round motion, a short pause (2 60ths of a second, one frame), then face the other way and chase
            again
     12-14  the same turn from a later start, with a one-second wait
     15     wait until it may keep its target, then chase again

   Code note: the head bone's turn and place (its matrix) is copied whole each time, to a place of its own, as the
   original does, so it rebuilds exactly.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_ChaseTarget(Thing *t) {
    ChaseState *s = (ChaseState *)t;
    Vec3 from;
    Mat44 m;
    Mat44 m2;
    u16 side;
    s32 motion;
    f32 left;
    s16 turn;

    /* First: an attack when the target is close in front. */
    if (!(u8)Caterpillar_WaitIfNotRoomOwner(t) &&
        Enemy_GetSideInView((ActorF2 *)t, (ActorF2 *)gCaterpillarTarget, 0xE38, 0x16, 400.0f) &&
        Caterpillar_ChooseMoveFromTable2((ActorF2 *)t)) {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        /* First frame: the route point, the motion, a turn if needed, a timer of 2, 3 or 5 seconds, and the
           message. */
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, D_24B1DC, t->rot[1]);
        if (t->nextNode == 0xFF) {
            Caterpillar_ChooseNextF2((ActorF2 *)t, 0);
            return;
        }
        s->framesChasing = 0;
        start_crawl_motion(t);
        TURN_BACK_IF_BEHIND(m);
        t->act[2] = 1;
        t->act[3] = 0;
        show_itself(t);
        t->timer1 = gCaterpillarWaits[random_number(1) & 3];
        t->timer1 /= gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        /* Start chasing again with a one-second timer. */
        t->act[2]++; /* on to the next piece */
        start_crawl_motion(t);
        t->timer0 = 60 / gFrameStep;
        s->framesChasing = 0;
        show_itself(t);
        return;
    case 1:
        /* Stop when it has lost interest, is close enough, or the goal left its view: rest when the chase motion
           is past frame 4, else pick another move. */
        if (t->interest[0][t->targetIndex] < 250 || t->targetDist <= 100.0f ||
            (s8)Enemy_IsInView((Actor *)t, t->goalPos, 0x9C68) == 0) {
            if (gCaterpillarChaseMotion[0] == t->motionTracks[0].motion && t->motionTracks[0].frame >= 4.0f) {
                t->act[2] = 3;
                t->spin[1] = 0;
                t->contactFlags |= 1;
                Caterpillar_SetMotion((ActorF2 *)t, 4, 0, 0.0f, 10.0f);
                Actor_ClearTrackRestartMarks((Actor *)t);
                return;
            }
            Caterpillar_ChooseNextF2((ActorF2 *)t, 0);
            return;
        }
        break;
    case 2:
        return;
    case 3:
        /* Coming to rest: the turn slows to nothing; when the motion ends (or a player is near), go to step 1. */
        t->rot[1] += t->spin[1];
        t->spin[1] = t->spin[1] + s->spinSlowdown;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) ||
            Caterpillar_IsPlayerNearAfterFrame((ActorF2 *)t, 34.0f)) {
            t->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
            t->act[1] = 1;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        return;
    case 4:
        /* The turn-round motion plays out; then a short pause (2 60ths of a second: one frame). */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 2 / gFrameStep;
        }
        return;
    case 5:
        /* After the pause: face the other way (half a turn) and chase from piece 0. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2] = 0;
            t->rot[1] ^= -0x8000;
            show_itself(t);
            /* Put two marks on the main animation (2 and 0x80) and restart the crawl at its frame 16 with no easing.
               What the two marks do is not known yet. */
            or_primary_motion_track_flags_82((DrawObjFull *)t);
            Caterpillar_SetMotion((ActorF2 *)t, 3, 0, 16.0f, 0.0f);
        }
        return;
    case 12:
        /* The same turn round, started elsewhere: the motion, the pause, the half turn, then a one-second wait. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 2 / gFrameStep;
        }
        return;
    case 13:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 60 / gFrameStep;
            t->rot[1] ^= -0x8000;
            show_itself(t);
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82((DrawObjFull *)t);
            Caterpillar_SetMotion((ActorF2 *)t, 3, 0, 16.0f, 0.0f);
        }
        return;
    case 14:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer0 <= 0) {
            t->act[2] = 0;
        }
        return;
    case 15:
        /* Wait until it may keep its target. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (Caterpillar_CanKeepTarget((ActorF2 *)t)) {
            t->act[2] = 0;
        }
        return;
    }
    /* Piece 1 carries on here: steer. disabled_feature_query_zero is a left-over debug switch that always answers 0
       on the disc, so the steering always runs. */
    if (disabled_feature_query_zero(0x40)) {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        return;
    }
    /* A wall in the way: follow the route, taking the next point within 50 of this one. No wall: steer at the
       target itself, and rest when it should let go and the target is within 200 in its 120-degree view. */
    if (Caterpillar_IsPathBlocked(t, gCaterpillarTarget->kind)) {
        if (s->wasBlocked) {
            gCaterpillarGoalDistance = measure_goal_distance(t);
        } else {
            gCaterpillarGoalDistance = 0.0f;
        }
        if (gCaterpillarGoalDistance <= 50.0f) {
            next_route_node(t);
        }
        s->wasBlocked = 1;
    } else {
        s->wasBlocked = 0;
        left = measure_goal_distance(t);
        if (Caterpillar_ShouldDropTarget((ActorF2 *)t) && t->targetDist < 200.0f &&
            Enemy_IsInView((Actor *)t, gCaterpillarTarget->pos, 0x5550)) {
            stop_crawling(t);
            return;
        }
        if (left <= 50.0f) {
            next_route_node(t);
        }
        t->goalPos[0] = gCaterpillarTarget->pos[0];
        t->goalPos[2] = gCaterpillarTarget->pos[2];
    }
    /* Turn round if the goal is behind; else turn toward it (within 180 degrees), and keep the turn so the rest at
       piece 3 can slow it down over 30 frames. Stop after 5 seconds of chasing. */
    TURN_BACK_IF_BEHIND(m2);
    turn = Enemy_TurnTowardPosF2(t, t->goalPos, t->turnSpeed2, 0x8000, t->unkC84);
    t->rot[1] += turn;
    t->spin[1] = turn;
    s->spinSlowdown = -(f32)(t->spin[1] / 30);
    if (++s->framesChasing >= 300 / gFrameStep) {
        stop_crawling(t);
        return;
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}
