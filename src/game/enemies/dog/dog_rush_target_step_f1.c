/* FILE 1 ONLY | game > enemies > dog > dog_rush_target_step_f1.c */
/* The dog, File 1: rushing at its target.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "dog.h"
#include "enemy_update.h"
#include "dog_rush_target_step_f1_decls.h"


/* Action 1, step 5: the dog runs at its target.

   What the player sees: the dog runs at the character, steering toward them, turning aside at walls, and turning round
   when they are behind it. Close and facing them, it picks its attack.
   When the game runs it: once a frame while the dog is in action 1, step 5.
   In: enemy, the dog. Out: nothing. Without a target, nothing happens.

   The pieces, in the order the step runs them:
        0  start the running animation (8); a dog coming out of its turn-to-target animations (0xE or 0xF) turns half
           round first; one second before it may choose again
        1  run. In order: time up, choose the next action; target in sight, within an eighth of a turn and 500 game
           units, choose the next action; target behind and over 300 game units away, turn (pieces 3 or 4); a wall,
           turn along it (piece 5) or give up when its interest in the target is under 250 (of 8191); otherwise steer
           at the target
        3  turn to the side until the target is within a sixteenth of a turn; then run again
        4  the about-turn animation; then face the other way and run again
        5  turn along a wall until its timer runs out; then run again
   Every frame the dog looks at its target (Dog_UpdateHeadTrack).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_RushTargetStep(Thing *enemy) {
    DogRushView *t = (DogRushView *)enemy;
    s16 turnStep;
    Thing *target = t->e.target;
    s8 wall;

    if (target == NULL) {
        return;
    }
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        if (t->e.motion == 0xF || t->e.motion == 0xE) {
            t->e.rot[1] += -0x8000;
        }
        Dog_ChangeMotion((Thing *)t, 8, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->seqByte = (u32)t->trackEndFrame;
        t->e.timer0 = 60 / gFrameStep;
        break;
    case 1:
        /* play the run at the speed its row of the enemy speed table gives */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->e.speedRow].unk4);
        if (--t->e.timer0 > 0) {
            break;
        }
        if (--t->e.timer1 < 0) {
            Dog_ChooseNextAction((Thing *)t);
            break;
        }
        if (!(Enemy_IsPlayerHidden((Thing *)t, target->kind) & 0xFF) &&
            !(t->e.targetAngle >= 0x2000 || t->e.targetAngle <= -0x2000) &&
            t->e.targetDist < 500.0f) {
            Dog_ChooseNextAction((Thing *)t);
            break;
        }
        if (t->e.targetAngle >= 0x4001 || t->e.targetAngle < -0x4000) {
            if (t->e.targetDist > 300.0f) {
                if (t->e.targetAngle >= 0x6001 || t->e.targetAngle < -0x6000) {
                    t->e.act[2] = 4;
                    Dog_StartTurnToTarget((Thing *)t);
                    break;
                }
                t->e.act[2] = 3;
                Dog_StartTurnToTargetSide((Thing *)t);
                break;
            }
        }
        wall = Dog_StartWallTurn((Thing *)t, &turnStep);
        if (wall != 0) {
            if (wall == 2) {
                if (t->e.interest[t->e.targetIsNpc][t->e.targetIndex] < 0xFA) {
                    Dog_PickIdleStep((Thing *)t);
                    break;
                }
                t->e.act[2] = 5;
                t->turnRate = turnStep;
                break;
            }
            if (t->e.targetAngle >= 0x6001 || t->e.targetAngle < -0x6000) {
                t->e.act[2] = 4;
                Dog_StartTurnToTarget((Thing *)t);
                break;
            }
            if (t->e.targetAngle >= 0x4001 || t->e.targetAngle < -0x4000) {
                t->e.act[2] = 3;
                Dog_StartTurnToTargetSide((Thing *)t);
                break;
            }
        } else {
            t->e.rot[1] += S16_ClampAbs(t->e.targetAngle, t->e.turnSpeed2);
        }
        break;
    case 3:
        t->e.rot[1] += t->turnRate;
        if (!(t->e.targetAngle >= 0x1000 || t->e.targetAngle <= -0x1000)) {
            t->e.act[2] = 1;
            Dog_ChangeMotion((Thing *)t, 8, 30.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->e.speedRow].unk4) > 0) {
            t->e.act[2] = 1;
            t->e.rot[1] += -0x8000;
            t->pushActive = 1;
            Dog_ChangeMotion((Thing *)t, 8, 30.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 5:
        t->e.rot[1] += t->turnRate;
        if (--t->e.timer3 < 0) {
            t->e.act[2] = 1;
            Dog_ChangeMotion((Thing *)t, 8, 30.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        }
        break;
    }
    Dog_UpdateHeadTrack((Thing *)t, 1);
}
