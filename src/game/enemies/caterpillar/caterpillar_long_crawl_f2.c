// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_long_crawl_f2.c */
/* The giant caterpillar (enemy type 10), File 2: the long crawl from point to point of its route.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "gamedecl.h"
#include "caterpillar_long_crawl_f2.h"
#include "enums/act_caterpillar.h"

/* Starts a turn or crawl motion from the frame that matches the motion playing now (Caterpillar_PickByMotionFrameKind),
   blending over 20 frames. */
#define SET_MOTION_FROM(motion, kind)                 \
    Caterpillar_SetMotion((ActorF2 *)t, motion, 0,    \
                          (u32)Caterpillar_PickByMotionFrameKind((ActorF2 *)t, kind), 20.0f)

/* Back to crawling (piece 1) after a turn, from the matching frame. */
#define CRAWL_ON()                                    \
    t->act[2] = 1;                                    \
    if (t->motionTracks[0].motion == 0x78) {          \
        SET_MOTION_FROM(2, 5);                        \
    } else {                                          \
        SET_MOTION_FROM(2, 6);                        \
    }

/* Starts the crawl motion (motion 2), or moves it on by one frame when it is playing already; clears both timers. */
#define KEEP_CRAWLING()                               \
    if (gCaterpillarCrawlMotion[0] != t->motionTracks[0].motion) { \
        Caterpillar_SetMotion((ActorF2 *)t, 2, 0, 0.0f, 10.0f);  \
    } else {                                          \
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);           \
    }                                                 \
    t->timer1 = 0;                                    \
    t->timer2 = 0

/* Action 1, step 8: after it climbed away, the caterpillar crawls a long way along its route, point to point, turning
   on the spot when the next point is not ahead. It heals 100 health every 3 seconds (up to 32,000).

   When the game runs it: every frame of the step. In: t, the caterpillar. Out: nothing.

   Step map:
     first  after 10 seconds, when the target is past 1280 game units along the room's depth (z) and inside a
            30-degree view of the room's own "ahead" (heading 0) for 30 frames in a row (1 second; this count is
            plain frames, not divided by gFrameStep), go for it (action 1, step 5)
     0xFF   pick the next route point; turn toward it if it is to one side, else crawl and tell the other players
            (message 0x3B)
     0      crawl
     1      crawl to the point; within 50 and once timer0 is out, take the next point (message 0x44; none: pick
            another move) with a timer of 2, 3 or 5 seconds; when the point goes out of view, turn
     2      turn on the spot (about 2.6 degrees a frame) until the motion ends or the point is in a 30-degree view
     after  pieces 0 and 1: after 20 seconds (or when a switch of the caterpillar's, unkD8A, is on; what sets it is
            not known yet), head back to the nearest route point (action 1, step 5); heal every 3 seconds

   Code note: the turn step is kept as a number with no minus sign (0xFE2C is the turn the other way) and read back
   as one that can be negative, and "side" is cut down to a small number again for the second test, as the original
   does, so the code rebuilds exactly.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_CrawlFarAlongRoute(Thing *t) {
    CrawlState *s = (CrawlState *)t;
    s16 yaw;
    s16 turn;
    s32 side;

    /* First: go for the target once it has been in view for 30 frames. */
    if (Caterpillar_IsRoomOwner(t) && t->act[2] > 0 && t->timer1 >= 600 / gFrameStep &&
        gCaterpillarTarget->pos[2] >= 1280.0f) {
        yaw = t->rot[1];
        t->rot[1] = 0;
        if (Enemy_IsInView((Actor *)t, gCaterpillarTarget->pos, 0x1554)) {
            if (++s->framesInView >= 30) {
                t->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
                t->act[1] = 5;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                t->rot[1] = yaw;
                t->goalPosVec = *(Vec3 *)gCaterpillarTarget->pos;
                return;
            }
        }
        t->rot[1] = yaw;
    }
    switch (t->act[2]) {
    case 0xFF:
        /* First frame: the next point; to one side (inside the 240-degree view, -1 or 1) it turns that way first. */
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, D_24B1DC, t->rot[1]);
        side = (s8)Enemy_IsInView((Actor *)t, t->goalPos, 0xAAA0);
        if (side != 0) {
            t->act[2] = 2;
            t->act[3] = 0;
            if ((s8)side == -1) {
                s->turnStep = 0xFE2C;
                SET_MOTION_FROM(5, 5);
            } else {
                s->turnStep = 0x1D4;
                SET_MOTION_FROM(6, 6);
            }
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        KEEP_CRAWLING();
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        KEEP_CRAWLING();
        return;
    case 1:
        /* Crawl to the point, measured across the floor. */
        D_24B1EC = t->goalPos[0] - t->pos[0];
        D_24B1E8 = t->goalPos[2] - t->pos[2];
        gCaterpillarGoalDistance = Math_SafeSqrt(D_24B1EC * D_24B1EC + D_24B1E8 * D_24B1E8);
        if (--t->timer0 <= 0) {
            t->timer0 = 0;
            if (gCaterpillarGoalDistance <= 50.0f) {
                s->unkD83 = 0;
                t->node = t->nextNode;
                t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, D_24B1DC, t->rot[1]);
                if (t->nextNode == 0xFF) {
                    Caterpillar_ChooseNextF2((ActorF2 *)t, 0);
                    return;
                }
                t->tellOthers = 0x44;
                t->act[2] = 1;
                t->timer1 = gCaterpillarWaits[random_number(1) & 3];
                t->timer1 /= gFrameStep;
            }
        }
        /* Steer toward it within 150 degrees; when it is out of view, turn on the spot (the side by the point). */
        turn = Enemy_TurnTowardPosF2(t, t->goalPos, t->turnSpeed, 0x6AA4, t->unkC84);
        switch ((s8)t->targetHidden) {
        case 0:
            t->rot[1] += turn;
            break;
        case 1:
        case -1:
            t->act[2] = 2;
            if (t->nextNode == 15) {
                s->turnStep = 0x1D4;
                SET_MOTION_FROM(6, 5);
            } else {
                s->turnStep = 0xFE2C;
                SET_MOTION_FROM(5, 6);
            }
            return;
        }
        break;
    case 2:
        /* Turning on the spot. */
        t->rot[1] += (s16)s->turnStep;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            CRAWL_ON();
        }
        if (Enemy_IsInView((Actor *)t, t->goalPos, 0x1554)) {
            CRAWL_ON();
        }
        return;
    }
    /* Pieces 0 and 1 carry on here: the clocks, heading back, and healing. */
    t->timer1++;
    t->timer2++;
    if (s->unkD8A != 0 || t->timer1 >= 1200 / gFrameStep) {
        if (Caterpillar_SetGoalToNearestNode((ActorF2 *)t, 0x7F)) {
            t->act[0] = CATERPILLAR_ACT_RUN_MOVE_ACTION_F2;
            t->act[1] = 5;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            t->goalPosVec = s->nearNodePos;
        }
    }
    if (t->timer2 >= 180 / gFrameStep) {
        t->timer2 = 0;
        if (t->hp < 32000) {
            t->hp += 100;
            s->healed += 100;
        }
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}
