/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_approach.c */
/* The alpha hunter, MA-124 (enemy type 22): the approach to its target (action 1, step 4) and its delayed
   appearance (action 5, hidden, step 2).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count frames, 30 a second in play; a count written as 60 / gFrameStep is one second in frames (gFrameStep is
   2 at 30 frames a second). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "alpha_hunter.h"
#include "gamma_hunter_f1.h"
#include "hit_shapes.h"
#include "regis_licker.h"
#include "game_enemies_alpha_hunter_decls.h"

#ifdef VERSION_F2
/* File 2's own versions of these. */
#define AlphaHunter_ChangeMotion AlphaHunter_ChangeMotionF2
#define AlphaHunter_ChangeMotionNoBlend AlphaHunter_ChangeMotionNoBlendF2
#define AlphaHunter_TryStartAttack AlphaHunter_TryStartAttackF2
#endif

void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);
void AlphaHunter_ClearAim(Thing *t);
s32 AlphaHunter_TryStartAttack(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);

/* The fade of its appearance: a mode and an alpha, at 0xCA0 in File 1 and at 0xCBA in File 2. */
#define FADE_MODE(t) VER((t)->unkCA0, (t)->unkCBA)
#define FADE_ALPHA(t) VER((t)->unkCA1, (t)->unkCBB)

/* Action 1, step 4. Closes in on its target with motion 3. Each frame, once its short wait (unkC, frames) is over, it
   tries to start an attack (AlphaHunter_TryStartAttack); that is its main job. When, during the approach, the target
   is within 200 game units and almost behind it (more than about 135 degrees, 0x6000, to either side), it makes a half
   turn (motion 0x1C) and goes on. Goes to step 0 when it loses the target and to step 3 (the chase) when its timer
   runs out.
   How the games differ: File 2 also puts it on the floor each frame (noFloor, the byte at 0xBBD of File 2's record,
   set to 0) and uses its own motion and attack routines.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_ApproachTarget(Thing *t) {
    s32 frames;

#ifdef VERSION_F2
    ((u8 *)t)[0xBBD] = 0;   /* File 2 clears this byte every frame */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_UpdateChaseGoal(t, 0);
        AlphaHunter_ChangeMotion(t, 3);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        AlphaHunter_ClearAim(t);
        break;
    case 1:
        /* The short wait first; after it, try an attack each frame. */
        if (*(s16 *)t->unkC != 0) {
            frames = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = frames;
            if ((s16)frames <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t) != 0) {
            AlphaHunter_ClearAim(t);
            break;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Enemy_UpdateChaseGoal(t, 1);
        AlphaHunter_TurnTowardPoint(t, t->goalPos, 0x200);
        AlphaHunter_AimBodyAtTarget(t, 1);
        if (!(Enemy_PickTarget(t, 0xFA) & 0xFF)) {
            AlphaHunter_ChangeAction(t, 1, 0);
            break;
        }
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            AlphaHunter_ChangeAction(t, 1, 3);
            break;
        }
        if (t->targetDist <= 200.0f && (t->targetAngle >= 0x6000 || t->targetAngle < -0x5FFF)) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x1C);
            AlphaHunter_ClearAim(t);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 1;
            t->rot[1] = t->rot[1] - 0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 3);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            AlphaHunter_ClearAim(t);
        }
        break;
    }
}

/* Action 5 (hidden), step 2, in both games' tables: the hunter appears after a wait. Shown and standing (motion 0,
   held), it waits until its enemy set is let go and then as many seconds as the set says. Then it plays animation
   0x19 (File 1 also drops ceiling debris) and then 0x18, and chooses to idle or roam. As it appears, a fade value of
   its appearance (with a mode: 1 while appearing, -1 when done) starts at 255 and falls by 3 a frame for up to 30
   frames (1 second), then by 60 a frame; the drawing code reads it.
   All the while nothing can hit it and players' aim and partners skip it (enemyFlags 1 and 0x200; 8 not known yet).
   Its push weight (how hard it is to shove) is 100 until it has appeared; then it gets its normal weight back.
   Runs every frame it is in that step.
   Name: worked out from what it does.

   How the games differ: File 2 keeps the fade in other bytes (0xCBA and 0xCBB) and does not call
   Effect_SpawnCeilingDebris.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_AppearAfterDelay(Thing *t) {
    s32 frames;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->posture = 0;
        t->weight = 0x64;
        AlphaHunter_ChangeMotion(t, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            t->unkC2B = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 0x1E;
            FADE_MODE(t) = 1;
            FADE_ALPHA(t) = 0xFF;
            AlphaHunter_ChangeMotion(t, 0x19);
#ifndef VERSION_F2
            Effect_SpawnCeilingDebris(t);
#endif
        }
        break;
    case 3:
        if (FADE_ALPHA(t) >= 3) {
            FADE_ALPHA(t) -= 3;
        } else {
            FADE_ALPHA(t) = 0;
        }
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 5;
            t->parts[1] = 0;
            FADE_MODE(t) = -1;
            FADE_ALPHA(t) = 0xFF;
            AlphaHunter_ChangeMotion(t, 0x18);
        }
        break;
    case 4:
        if (FADE_ALPHA(t) >= 0x3C) {
            FADE_ALPHA(t) -= 0x3C;
        } else {
            FADE_ALPHA(t) = 0;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->parts[1] = 0;
            FADE_MODE(t) = -1;
            FADE_ALPHA(t) = 0xFF;
            AlphaHunter_ChangeMotion(t, 0x18);
            t->weight = Actor_GetPushWeight(t);
        }
        break;
    case 5:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}
