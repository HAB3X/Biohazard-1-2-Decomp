/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_turns.c */
/* The tentacle tip (enemy type 55): walking to its target and turning to face it.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"

/* File 2 has its own copies of these four functions, under other names. */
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

/* Move, step 4: the tentacle tip walks toward its target.

    What the player sees: it crawls at the character (animation 1), steering by at most about 4 degrees a frame.
   Runs every frame while it is in action 1, step 4.
   In: t, the tentacle tip. Out: nothing; when its time runs out (5 to 10 seconds) or the target is within 100 game
   units, it chooses its next action.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_WalkToTarget(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        /* 0x16C (364) is about 2 degrees (0x10000 is a full turn); times gFrameStep (2) about 4 degrees a frame */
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
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* Move, step 5: the tentacle tip walks toward its target the faster way (animation 2, at the second speed of its speed
    row). Otherwise the same as TentacleTip_WalkToTarget.

   Runs every frame while it is in action 1, step 5; you see it crawl at a player faster. In: t, the tentacle tip.
   Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][1]);
        break;
    }
}

/* Move, step 6: the tentacle tip turns on the spot to face its target.

   What the player sees: it turns left or right (animation 3 or 4) until the character is within about 11 degrees of
   straight ahead, or its time runs out.
    Runs every frame while it is in action 1, step 6. It turns by at most turnStep a frame: 0x16C (about 2 degrees)
   times gFrameStep, about 4 degrees a frame.
   In: t, the tentacle tip. act[3] holds the move step to go on to. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}
