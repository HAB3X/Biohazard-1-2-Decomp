/* BOTH GAMES | game > enemies > licker > licker_dispatch_and_idle_steps.c */
/* Licker (type 0), File 1: the dispatchers of actions 2 to 5 and the steps of idling, side stepping, turning, falling
   down and waiting to come out. Which function runs each step is listed in licker.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "game_enemies_licker_decls.h"



/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 2 (attacking): shows the licker at full colour on its first frame and runs the step in act[1].
   Runs every frame it is in action 2 in File 1, and action 2 in File 2.
   File 1: Steps (gLickerAttackSteps): 0 Licker_MeleeAttackStep, 1 Licker_ReachForTargetStep, 2 Licker_PounceStep, 3
   Licker_HoldTargetStep.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_RunAttackAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gLickerAttackSteps[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4 (down or dead): on its first frame shows it at full colour and sets it to hold on to the floor, then
   runs the step in act[1].
   Runs every frame it is in action 4 in File 1, and action 4 in File 2.
   Steps: None, listed at Licker_RunAttackAction above.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_RunDownAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->posture = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gLickerDownSteps[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 3 (hurt): marks its enemy set as hurt, on the first frame shows it at full colour, then runs the step in
   act[1].
   Runs every frame it is in action 3 in File 1, and action 3 in File 2.
   Steps: None, listed at Licker_RunAttackAction above.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gLickerHurtSteps[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 5 (hidden): makes it unhittable, switches its floor handling off, on the first frame restores full colour,
   then runs the step in act[1].
   Runs every frame it is in action 5 in File 1, and action 5 in File 2.
   Steps: None, listed at Licker_RunAttackAction above.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_RunHiddenAction(Thing *t) {
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gLickerHiddenSteps[t->act[1]](t);
}

#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
#define Licker_ChangeAction \
    Licker_StartActionSavingOld
#endif
void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Licker_ChooseNextAction(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 2, step 0. Plays its close attack (motion 0x18 or 0x19, by act[3]) with the matching contact box, then
   picks the next action.
   Where it sits: action 2 (Licker_RunAttackAction), step 0 in File 1, and row 0 of gLickerAttackStepsF2 in File 2.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_MeleeAttackStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        if (t->act[3] != 0) {
            Licker_SetMotion(t, 0x18, 0.0f);
            Sound_StartFromBank(t, 4, 1);
        } else {
            Licker_SetMotion(t, 0x19, 0.0f);
            Sound_StartFromBank(t, 5, 1);
        }
        Actor_SetTrackRestartMarks(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            t->parts[33] |= 1;
            Licker_ChooseNextAction(t);
        }
        break;
    case 0xC:
        t->act[2] = 0;
        break;
    }
}
s32 get_first_room_owner(s32 room);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void Licker_PickIdleStep(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4, step 0. Puts the licker at its surface height (turned half round after the falling recoil, motion
   0x23), plays motion 0x29, then lies down: step 3 alive, step 2 dead.
   Where it sits: action 4 (Licker_RunDownAction), step 0 in File 1, and row 0 of gLickerDownStepsF2 in File 2.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_FallDownStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x23) {
            t->rot[1] += -0x8000;
        }
        t->pos[1] = FIELD(t, f32, 0xD2C);
        Licker_SetMotion(t, 0x29, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Licker_ChooseLieStepByHealth(t);
        }
        break;
    }
}

/* Waits in its idle motion until its set record is released (gEnemySetsReleased), then, on the console that owns the
   room, tells the others and starts idling.
   Runs every frame it is in action 5 (Licker_RunHiddenAction), step 0 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_WaitToComeOutStep(Thing *t) {
    t->moveFlags |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        switch (t->posture) {
        case 0:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 1:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 2:
            Licker_SetMotion(t, 1, 0.0f);
            break;
        }
        Actor_SetTrackRestartMarks(t);
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(t->room)) {
            if (gEnemySets[t->set].released != 0) {
                t->unkC2B = 0;
                D_0071A05A[t->set * 0x60] = 0;
                Enemy_SendChangedMessage(t, 0x32);
                Licker_PickIdleStep(t);
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f);
        break;
    }
}
void Licker_AfterHitStep(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 3, step 0. Plays a reaction motion (0x1F plus the variant in act[3]), then goes on by its health.
   Where it sits: action 3 (Licker_RunHurtAction), step 0 in File 1, and row 0 of gLickerHurtStepsF2 in File 2.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Licker_SetMotion(t, t->act[3] + 0x1F, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Licker_AfterHitStep(t);
        }
        break;
    }
}


void Licker_LeaveRestingPoseStep(Thing *t);
extern f32 gEnemySpeeds[][3];

/* Action 1, step 8. Plays its idle motion once (the ceiling one on the ceiling), then picks the next action.
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 8.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_IdleThenChooseStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (t->posture) {
        case 0:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 1:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 2:
            Licker_SetMotion(t, 1, 0.0f);
            break;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Licker_ChooseNextAction(t);
        }
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 9. Side steps (motion 0xB or 10, by act[3]) until the wait ends, then picks the next action.
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 9 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_SideStepOppositeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            Licker_SetMotion(t, 0xB, 0.0f);
        } else {
            Licker_SetMotion(t, 0xA, 0.0f);
        }
        Actor_SetTrackRestartMarks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Licker_ChooseNextAction(t);
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 0. Idles until the wait, counted in loops of the motion, ends, then picks an idle step; goes for a
   target that comes within 250.
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (t->posture) {
        case 0:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 1:
            Licker_SetMotion(t, 0, 0.0f);
            break;
        case 2:
            Licker_SetMotion(t, 1, 0.0f);
            break;
        }
        Actor_SetTrackRestartMarks(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                Licker_PickIdleStep(t);
            }
        } else if (Enemy_PickTarget(t, 0xFA)) {
            Licker_ReactToTarget(t);
        }
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

void Licker_ChangeAction(Thing *t, s32 act, s32 step);

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Step 7 of the Licker's "moving about" action (action 1): it side-steps while turning to face its target.

   What the player sees: the Licker shuffles sideways, left or right, and keeps turning towards you. After a set wait it
   picks what to do next.
   When the game runs it: once a frame while the Licker is in action 1 step 7 (Licker_SideStepTurnStep).
   In: t, the Licker. act[3] says which side: not 0 picks animation 0xA, 0 picks animation 0xB (which of the two is left
   and which right is not known yet).
   Out: nothing; the Licker itself is changed.

   The pieces, by the number in t->act[2]:
        0           start the side-step animation
        1           turn towards the target and play the animation until the wait (timer1) runs out
        0xA, 0xB    the Licker was resting on a wall or ceiling: leave that pose first

   File 2 has its own copy of this step, in licker_steps_f2.c.

   Runs every frame it is in action 1 (Licker_RunMovingAction), step 7.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in licker_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_SideStepTurnStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        /* Piece 0: start the animation for the chosen side, from its first frame. */
        t->act[2]++;
        if (t->act[3] != 0) {
            Licker_SetMotion(t, 0xA, 0.0f);
        } else {
            Licker_SetMotion(t, 0xB, 0.0f);
        }
        Actor_SetTrackRestartMarks(t);
        break;
    case 1:
        /* Piece 1: count the wait down. When it is over, choose the next action. */
        if (--t->timer1 < 0) {
            Licker_ChooseNextAction(t);
        } else {
            /* Until then, turn towards the target: targetAngle is how far off the target is, and the turn this frame is
               that much but never more than the Licker's turning speed. */
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        /* Play the animation at the Licker's own speed (the first number in its row of the enemy speed table). */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        /* Pieces 0xA and 0xB: handled by the step that takes it out of its resting pose. */
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 4. Turns on the spot (motion 0xC or 13) until it nearly faces its target or the wait ends, then
   goes on to the step saved in act[3].
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_TurnToFaceTargetStep(Thing *t) {
    s16 n;

    t->skipRootMotion = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->targetAngle < 0) {
            Licker_SetMotion(t, 0xD, 0.0f);
        } else {
            Licker_SetMotion(t, 0xC, 0.0f);
        }
        t->turnStep = gFrameStep * 585;
        Actor_SetTrackRestartMarks(t);
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            Licker_ChangeAction(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnStep);
        }
        Actor_AdvanceMotionTracks(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}
