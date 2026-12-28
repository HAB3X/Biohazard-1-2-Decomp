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

/* Action 1 (moving about), step 14: the licker crawls up onto the ceiling. It runs every frame of the step; you see it
   crawl on in its running motion (7) until it clings to the ceiling (posture 2), then it starts an idle step. Pieces
   10 and 11 first stand it up from its resting crouch (Licker_LeaveRestingPoseStep).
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
        /* Play the animation on at its running speed (its row of the speed table); the animation moves it. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn1[t->speedRow].x);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 3 (hurt), step 2: after a hard hit on the floor. It runs every frame of the step; you see the licker reel
   back and fall over (motion 0x23), then it is down (action 4, step 0).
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_StartActionSavingOld(t, 4, 0);
        }
        break;
    }
}

/* Action 4 (down), step 4: runs every frame while the licker settles on the floor (motion 0x2D). Then with health
   left it lies on its other side (step 7), else it collapses dead (step 6).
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                Licker_StartActionSavingOld(t, 4, 7);
            } else {
                Licker_StartActionSavingOld(t, 4, 6);
            }
        }
        break;
    }
}

/* Goes on after a hit, when the flinch or recoil animation ends (Licker_Flinch, Licker_RecoilStep call it). With no
   health left, or when its knock-down count (it builds with each hit; 1000 knocks it down) has reached 1000, it goes
   down (action 4, step 4). After the flinch whose motion is 0x21 (its flinches are motions 0x1F on) it crouches and
   waits (action 1, step 10). Else it picks its next move.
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

/* Starts the first animation of a licker the room has just placed, so you see it in the right pose: one placed down
   (action 4) lies in motion 0x2C (lying, step 3) or 0x30 (lying on its other side, other steps); any other stands in
   motion 0, its idle. Who calls it: not found in the decompiled code yet.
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

/* After the licker has crawled onto another surface, starts again the animation of the step it was in (kind, an
   action 1 step), so you see it carry on as before. Licker_ChangeSurfaceStep calls it.
   - route walk and walking chase (steps 1 and 5): the walk (motion 6);
   - running chase and walk onto the ceiling (6 and 14): the run (motion 7);
   - the side-steps (7 and 9): the sideways crawl that matches the one it had (motion 10 after 14 or 16, 11 after 15
     or 17);
   - any other: the idle (motion 0; 1 on the ceiling).
   File 2 numbers its steps its own way: File 1's back-away (11) and walk onto the ceiling (17) are 14 here, and its
   step 12 is gone.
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
