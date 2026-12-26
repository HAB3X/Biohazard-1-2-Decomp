/* BOTH GAMES | game > enemies > licker > licker_turn_and_hidden_steps.c */
/* Licker (type 0): the steps of turning away or on the spot, side stepping while turning, walking in, fading out
   when dead and
   waiting hidden for its enemy set's signal.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "game_enemies_licker_decls.h"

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
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Licker_PickIdleStep(Thing *t, s32 a);
/* Code note: declared with no parameter list because tick_spin_in_place calls it without the range (match: no
   prototype, as tick_spin_in_place leaves the range out); the rebuilt code is the same. */
s32 Enemy_PickTarget();

void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChooseNextAction(Thing *t);

/* Action 5 (hidden), step 3: a licker that died comes back by walking in at the room's respawn point
   (Licker_ReturnFromHidingStep picks this step). You see it appear and crawl in (motion 6) for five seconds (300
   60ths of a second); then it is no longer hidden and starts moving about (action 1, step 0).
   Name: worked out from what it does.
   File 2 does not use it: its hidden step 3 does nothing.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_WalkInStep(Thing *t) {
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Licker_SetMotion(t, 6, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 300 / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            /* No longer hidden (hidden step 0), in its own byte (0xC2B; File 2: 0xC48) and in its enemy set; online,
               message 0x32 sends the hidden step to the other players. */
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Licker_ChangeAction(t, 1, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 1 (moving about), step 12: the licker side-steps round its target. You see it crawl sideways (motion 10
   when act[3], the step's variant, is set; else motion 11, the other side) while turning to face you, until its time
   (timer1) runs out; then it picks its next move. The code is the same as step 7: the original has it twice. Pieces
   10 and 11 first stand it up from its resting crouch.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_SideStepTurnRepeatStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->act[3] != 0) {
            Licker_SetMotion(t, 0xA, 0.0f);
        } else {
            Licker_SetMotion(t, 0xB, 0.0f);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0) {
            Licker_ChooseNextAction(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed); /* turn toward it, at most turnSpeed a frame */
        }
        /* Play the animation on at its walking speed (its gEnemySpeeds row); the animation moves it. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1 (moving about), step 10: the licker turns its back on its target. You see it turn on the spot (its turning
   motions, 13 when act[3] is set, else 12) until it faces away or its time (timer1) runs out; then it backs away
   (step 11). Pieces 10 and 11 first stand it up from its resting crouch.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_TurnAwayStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->act[3] != 0) {
            Licker_SetMotion(t, 0xD, 0.0f);
        } else {
            Licker_SetMotion(t, 0xC, 0.0f);
        }
        /* At most 585 a 60th of a second (0x10000 is a full turn: about 3 degrees), times gFrameStep. */
        t->turnStep = gFrameStep * 585;
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Facing away: the target more than 0x7000 (about 158 degrees) to either side. */
        if (--t->timer1 < 0 || t->targetAngle > 0x7000 || t->targetAngle < -0x7000) {
            Licker_ChangeAction(t, 1, 0xB);
        } else {
            t->rot[1] += S16_ClampAbs((s16)(u16)(t->targetAngle + 0x8000), t->turnStep);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1 (moving about), step 3: one of the licker's idle steps. You see it turn on the spot (act[3], the step's
   variant, set: one way with motion 12; else the other way with motion 13), about 3 degrees a 60th of a second,
   until its time (timer1) runs out; then it picks another idle step. Meanwhile, when it finds a target it reacts.
   Name: worked out from what it does (an early name, still in lower case).
   Games: Both games.
   Versions: Japanese. */
void tick_spin_in_place(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* 585 a 60th of a second (0x10000 is a full turn: about 3 degrees), times gFrameStep. */
        if (t->act[3] != 0) {
            t->turnStep = gFrameStep * 585;
            Licker_SetMotion(t, 0xC, 0.0f);
        } else {
            t->turnStep = gFrameStep * -585;
            Licker_SetMotion(t, 0xD, 0.0f);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        t->rot[1] += t->turnStep;
        /* The 0xFA (250) passed here goes to Licker_PickIdleStep, which takes no such number: it is unused. */
        if (--t->timer1 < 0) {
            Licker_PickIdleStep(t, 0xFA);
        } else {
            /* @bug (in the original game): no interest limit (the range other steps give, 250) is passed to
               Enemy_PickTarget, so it uses whatever number was left in the place the limit goes. */
            if (Enemy_PickTarget(t)) {
                Licker_ReactToTarget(t);
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4 (down), step 8: a dead licker that comes back later fades away. You see its body fade out over one second
   (60 60ths); then it is hidden (action 5, step 1), its enemy set records that, and online the other players are
   told.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_FadeOutStep(Thing *t) {
    s16 frames;
    u8 level;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        frames = 60 / gFrameStep;
        t->timer0 = frames;
        t->timer1 = frames;
        break;
    case 1:
        if (--t->timer1 <= 0) {
            Licker_ChangeAction(t, 5, 1);
            /* Hidden step 1 (stored as step + 1) in its own byte (0xC2B; File 2: 0xC48) and its enemy set; online,
               message 0x32 sends it to the other players. */
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 2;
            gEnemySets[t->set].hiddenStep = 2;
            Enemy_SendChangedMessage(t, 0x32);
        } else {
            /* Fade: colour and see-through fall from 255 to 0 as the second runs out. */
            level = t->timer1 * 255 / t->timer0;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = level;
        }
        break;
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_hidden_and_react_f2.c. */
/* Action 5 (hidden), step 4: a licker that waits out of sight for a signal. It runs every frame the licker is in this
   step. It stays hidden until the room's script releases its enemy set (the group of enemies it was placed with), then
   you see it for params[5] seconds (a number set by the room) in motion 6, its shown pose. Then it hides (piece 3)
   and its hidden step becomes 5; online, the other players are told.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_hidden_and_react_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_HiddenSignalStep(Thing *t) {
    t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->posture = 0; /* lined up as on the floor */
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Licker_SetMotion(t, 6, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            t->timer1 = t->params[5] * 60 / gFrameStep; /* params[5] seconds (60ths, halved by gFrameStep) */
        }
        break;
    case 2:
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            /* Hidden step 5 (stored as step + 1) in its own byte (0xC2B; File 2: 0xC48) and its enemy set; online,
               message 0x32 sends it to the other players. */
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 6;
            gEnemySets[t->set].hiddenStep = 6;
            Enemy_SendChangedMessage(t, 0x32);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 3:
        t->visible = 0; /* not drawn */
        break;
    }
}
