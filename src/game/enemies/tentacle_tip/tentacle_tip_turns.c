/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_turns.c */
/* GAME.BIN: action states of several enemy kinds, a motion layer's step and a fading effect. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"

/* File 2 names these callees by its own addresses. */
#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
#define AlphaHunter_ChangeMotionNoBlend \
    AlphaHunter_ChangeMotionNoBlendF2
#define Licker_ChangeAction \
    Licker_StartActionSavingOld
#define AlphaHunter_ChangeMotion \
    AlphaHunter_ChangeMotionF2
#endif
extern f32 gEnemySpeeds[][3];
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
void TentacleTip_ChooseAction(Thing *t);

/* Variant F walking (motion 1) towards its target; picks the next action when the timer ends or the target is within
   100.
   Both games. */
void TentacleTip_WalkToTarget(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->turnStep = gFrameStep * 0x16C;
        break;
    case 1:
        if (--t->timer1 < 0) {
            TentacleTip_ChooseAction(t);
        } else {
            if (t->targetDist < 100.0f) {
                TentacleTip_ChooseAction(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnStep);
            }
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        break;
    }
}

/* As TentacleTip_WalkToTarget, with motion 2 and its speed.
   Both games. */
void TentacleTip_WalkToTargetB(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 2, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->turnStep = gFrameStep * 0x16C;
        break;
    case 1:
        if (--t->timer1 < 0) {
            TentacleTip_ChooseAction(t);
        } else {
            if (t->targetDist < 100.0f) {
                TentacleTip_ChooseAction(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnStep);
            }
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][1]); /* move the animation on by one frame */
        break;
    }
}

/* Variant F turning on the spot (motion 3 or 4 by the side) until it nearly faces its target or the timer ends, then
   the action step kept in act[3].
   Both games. */
void TentacleTip_TurnToTarget(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->targetAngle < 0) {
            Variant_KeepOrPickMotion(t, 3, 0.0f);
        } else {
            Variant_KeepOrPickMotion(t, 4, 0.0f);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->turnStep = gFrameStep * 0x16C;
        break;
    case 1:
        if (--t->timer1 < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            TentacleTip_StartActionSavingOld(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnStep);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
