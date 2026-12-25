/* FILE 2 ONLY | game > enemies > licker > licker_start_and_recoil_f2.c */
/* Licker (type 0), File 2's own versions of: walking onto the ceiling, the falling recoil, lying down, going on after a
   hit and starting the first motion. File 1's are in licker.c and licker_choose_and_start.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "gamma_hunter_f1.h"
#include "enemy_update.h"
#include "game_enemies_licker_decls.h"
#include "enums/act_licker.h"

void Licker_SetMotionF2(Thing *t, s32 motion, f32 start);

void Licker_StartActionSavingOld(Thing *t, u8 act, u8 step);
void Licker_PickIdleStep(Thing *t);
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChooseNextAction(Thing *t);

/* Action 1, step 14. Walks on (motion 7) until it has reached the ceiling, then idles.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_WalkOntoCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(t, 7, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (t->posture == 2) {
            Licker_PickIdleStep(t);
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn1[t->speedRow].x); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 3, step 2. Plays the falling recoil (motion 0x23), then goes down (action 4).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_RecoilFallStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(t, 0x23, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Licker_StartActionSavingOld(t, 4, 0);
        }
        break;
    }
}

/* Action 4, step 4. Plays motion 0x2D (settling on the floor), then lies there (step 7) or is dead (step 6), by its
   health.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_LieDownStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(t, 0x2D, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                Licker_StartActionSavingOld(t, 4, 7);
            } else {
                Licker_StartActionSavingOld(t, 4, 6);
            }
        }
        break;
    }
}

/* Goes on after a hit. Without health, or when the knock-down is 1000, it goes down (action 4, step 4); after
   motion 0x21 it crouches (action 1, step 10); else it picks its next action.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_AfterHitStep(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0; /* no health left */
        }
        Licker_StartActionSavingOld(t, 4, 4);
    } else if (t->motion == 0x21) {
        Licker_StartActionSavingOld(t, 1, 0xA);
    } else {
        Licker_ChooseNextAction(t);
    }
}

/* Starts the motion of a licker that has just been set up: lying down in action 4 (0x2C in step 3, else 0x30), else
   motion 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_StartFirstMotion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == LICKER_ACT_RUN_DOWN_ACTION) {
        if (t->act[1] == 3) {
            Enemy_StartMotionF2(t, 0x2C, z, z);
        } else {
            Enemy_StartMotionF2(t, 0x30, z, z);
        }
    } else {
        Enemy_StartMotionF2(t, 0, z, z);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Goes back to the motion of the given step after the licker has changed to another surface (File 2's step numbers:
   File 1's 11 and 17 are 14 here, and 12 is gone).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_RestoreStepMotion(Thing *t, s8 kind) {
    switch (kind) {
    case 1:
    case 5:
        Licker_SetMotionF2(t, 6, 0.0f);
        break;
    case 6:
    case 14:
        Licker_SetMotionF2(t, 7, 0.0f);
        break;
    case 7:
    case 9:
        if (t->motion == 14 || t->motion == 16) {
            Licker_SetMotionF2(t, 0xA, 0.0f);
        } else if (t->motion == 15 || t->motion == 17) {
            Licker_SetMotionF2(t, 0xB, 0.0f);
        }
        break;
    default:
        switch (t->posture) {
        case 0:
            Licker_SetMotionF2(t, 0, 0.0f);
            break;
        case 1:
            Licker_SetMotionF2(t, 0, 0.0f);
            break;
        case 2:
            Licker_SetMotionF2(t, 1, 0.0f);
            break;
        }
        break;
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
