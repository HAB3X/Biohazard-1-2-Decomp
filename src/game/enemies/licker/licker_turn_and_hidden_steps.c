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
/* Written this way so it rebuilds the original exactly; the game plays the same. match: no prototype, as
   tick_spin_in_place leaves the range out. */
s32 Enemy_PickTarget();

void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChooseNextAction(Thing *t);

/* Action 5, step 3. Walks in (motion 6) for five seconds, then tells its enemy set it is out and goes to action 1.
   Name: worked out from what it does.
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
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Licker_ChangeAction(t, 1, 0);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 1, step 12. Side steps (motion 0xA or 11, by act[3]) while turning toward the target, until the wait
   ends. The code is the same as step 7: the original has it twice.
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
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 10. Turns its back on the target (motion 0xC or 0xD) until it faces away or the wait ends, then
   goes to step 11 (back away).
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
        t->turnStep = gFrameStep * 585;
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0 || t->targetAngle > 0x7000 || t->targetAngle < -0x7000) {
            Licker_ChangeAction(t, 1, 0xB);
        } else {
            t->rot[1] += S16_ClampAbs((s16)(u16)(t->targetAngle + 0x8000), t->turnStep);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 3. Turns on the spot to the side act[3] gives until the timer ends, then idles, unless a target
   comes within 250.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void tick_spin_in_place(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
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
        if (--t->timer1 < 0) {
            Licker_PickIdleStep(t, 0xFA);
        } else {
            if (Enemy_PickTarget(t)) {
                Licker_ReactToTarget(t);
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4, step 8. Fades the dead licker out over one second, then marks its enemy set as hidden, tells the others
   and goes to action 5, step 1.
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
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 2;
            gEnemySets[t->set].hiddenStep = 2;
            Enemy_SendChangedMessage(t, 0x32);
        } else {
            level = t->timer1 * 255 / t->timer0;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = level;
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_hidden_and_react_f2.c. */
/* Action 5, step 4. Stays hidden until its enemy set is released, then shows (motion 6) for a number of seconds set
   by the room, tells the others and hides again.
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
        t->posture = 0;
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Licker_SetMotion(t, 6, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            t->timer1 = t->params[5] * 60 / gFrameStep;
        }
        break;
    case 2:
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 6;
            gEnemySets[t->set].hiddenStep = 6;
            Enemy_SendChangedMessage(t, 0x32);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 3:
        t->visible = 0; /* not drawn */
        break;
    }
}
