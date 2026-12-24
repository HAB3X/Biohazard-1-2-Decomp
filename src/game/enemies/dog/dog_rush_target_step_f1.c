/* FILE 1 ONLY | game > enemies > dog > dog_rush_target_step_f1.c */
/* Action 1, step 5: rushes toward the target in motion 8, steering around walls or turning around when the target is
   behind it, and chooses the next action once close and facing it. */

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


/* Action 1, step 5: rushes toward the target in motion 8, steering around walls or turning around when the target is
   behind it, and chooses the next action once close and facing it.
   File 1 only. */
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
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        t->seqByte = (u32)t->trackEndFrame;
        t->e.timer0 = 60 / gFrameStep;
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->e.speedRow].unk4);
        if (--t->e.timer0 > 0) {
            break;
        }
        if (--t->e.timer1 < 0) {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate((Thing *)t);
            break;
        }
        if (!(Enemy_IsPlayerHidden((Thing *)t, target->kind) & 0xFF) &&
            !(t->e.targetAngle >= 0x2000 || t->e.targetAngle <= -0x2000) &&
            t->e.targetDist < 500.0f) {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate((Thing *)t);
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
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->e.speedRow].unk4) > 0) {
            t->e.act[2] = 1;
            t->e.rot[1] += -0x8000;
            t->pushActive = 1;
            Dog_ChangeMotion((Thing *)t, 8, 30.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        break;
    case 5:
        t->e.rot[1] += t->turnRate;
        if (--t->e.timer3 < 0) {
            t->e.act[2] = 1;
            Dog_ChangeMotion((Thing *)t, 8, 30.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        }
        break;
    }
    Dog_UpdateHeadTrack((Thing *)t, 1);
}
