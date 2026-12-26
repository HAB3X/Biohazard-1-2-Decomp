/* FILE 1 ONLY | game > enemies > giant spider > giant_spider_chase_f1.c */
/* Giant spider (type 7), File 1: standing, chasing and turning to its target.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "game_enemies_giant_spider_decls.h"


void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantSpider_ChooseAction(Thing *t);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;
extern ActorSpeed gEnemySpeeds[];

/* Action 1, step 3: the spider stands still until its wait (1 to 2 seconds, from GiantSpider_SetStepTimers) is over,
   then picks its next action.
   Runs every frame of the step; you see the spider stand still.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0) {
            GiantSpider_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 4: the spider chases its target with its walking motion, turning toward it at most 0x16C a frame
   (about 2 degrees; 0x10000 is a full turn), until its wait ends or the target is near enough (its chase range: 600
   game units on the floor, 250 on a wall, 100 on the ceiling, set by GiantSpider_ChooseAction). A wall it cannot climb
   in its way sends it to drop to the floor (action 1, step 6); otherwise it first steers off edges
   (GiantSpider_SteerOffSurface).
   Runs every frame of the step; you see the spider come after you.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_ChaseStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GiantSpider_PlayMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        return;
    case 1:
        if (--t->timer1 < 0) {
            GiantSpider_ChooseAction(t);
        } else if (t->targetDist < t->chaseRange) {
            GiantSpider_ChooseAction(t);
        } else if (GiantSpider_IsBlockedByUnclimbableWall(t)) {
            GiantSpider_StartAction(t, 1, 6);
        } else if (!(s8)GiantSpider_SteerOffSurface(t)) {
            t->rot[1] += S16_ClampAbs(t->targetAngle, 0x16C);
        }
        /* the animation at its row's walking speed */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Action 1, step 5: the spider turns on the spot toward its target, with the turning motion for that side (7 or 8), at
   most 0xCC a 60th of a second (about 1.1 degrees), until it nearly faces it (within 0x800 either side, about 11
   degrees) or its wait ends; then it chooses its next action.
   Runs every frame of the step; you see the spider turn to face you.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantSpider_TurnToTargetStep(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->targetAngle < 0) {
            GiantSpider_PlayMotion(t, 7, 0.0f);
        } else {
            GiantSpider_PlayMotion(t, 8, 0.0f);
        }
        t->turnStep = gFrameStep * 0xCC;
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            GiantSpider_ChooseAction(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnStep);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
