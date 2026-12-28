/* BOTH GAMES | game > enemies > licker > licker_dispatch_and_idle_steps.c */
/* Licker (type 0): what runs each action but moving, and the steps of idling, side stepping, turning, slashing,
   flinching, falling down and waiting to come out. Both games use Licker_IdleThenChooseStep, Licker_IdleStep and
   Licker_TurnToFaceTargetStep; the rest is File 1's, and File 2 has its own in licker_steps_f2.c. Which function runs
   each step is listed in licker.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   The "Runs every frame" lines give each step's place in the enemy's tables: act[0] is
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
#include "game_enemies_licker_types.h"



/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 2 (attacking): shows the licker at full colour on its first frame (red, green, blue and opacity all 0xFF, the
   most) and runs the attack step in act[1].
   Runs every frame it is in action 2; you see it lash out, reach, pounce or hold you.
   Steps (gLickerAttackSteps): 0 Licker_MeleeAttackStep, 1 Licker_ReachForTargetStep, 2 Licker_PounceStep, 3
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
/* Action 4 (down or dead): on its first frame shows it at full colour and sets it to hold on to the floor (posture 0),
   then runs the down step in act[1].
   Runs every frame it is in action 4; you see it fall, lie, get up or die.
   Steps (gLickerDownSteps): 0 Licker_FallDownStep, 1 Licker_ReviveA, 2 Licker_CollapseA, 3 Licker_LieStep, 4
   Licker_LieDownStep, 5 Licker_ReviveB, 6 Licker_CollapseB, 7 Licker_LieOtherSideStep, 8 Licker_FadeOutStep.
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
/* Action 3 (hurt): marks its enemy set as hurt this frame, on the first frame shows it at full colour, then runs the
   hurt step in act[1].
   The mark is bit 0x10 of the set's dead byte: the game clears it before every enemy's update, and the computer
   partners' fighting plans read it to see the enemy reeling.
   Runs every frame it is in action 3; you see it flinch, recoil or fall off its surface.
   Steps (gLickerHurtSteps): 0 Licker_Flinch, 1 Licker_RecoilStep, 2 Licker_RecoilFallStep, 3
   Licker_KnockedOffSurfaceStep, 4 Licker_FallFromSurfaceStep, 5 Licker_RecoilAndFall.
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
/* Action 5 (hidden): nothing can hit it (noHitTimer 0xFF), it is not put on the floor, nobody aims at it (enemy flags
   0x301: players' aim 1, partners 0x200, and 0x100, not known yet); on the first frame it gets back full colour; then
   it runs the hidden step in act[1].
   Runs every frame it is in action 5, before the licker comes into play; you see nothing, or it dropping or walking in.
   Steps (gLickerHiddenSteps): 0 Licker_WaitToComeOutStep, 1 Licker_ReturnFromHidingStep, 2 Licker_DropInStep, 3
   Licker_WalkInStep, 4 Licker_HiddenSignalStep, 5 Licker_HideStep.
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
/* Action 2, step 0: the licker's close attack: one of two swipes, by the variant in act[3] (motion 0x18 with sound 4,
   or 0x19 with sound 5). Its attack can hurt while the motion plays (bit 0 of its contact byte off); when the motion
   ends it stops hurting (the bit on again) and the licker picks its next action. Piece 0xC (12) only sends it back to
   piece 0.
   Runs every frame it is in action 2, step 0; you see it lash out at you.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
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
/* Action 4, step 0: the licker drops to the ground: it is put at the height of the floor below it, turned half
   round first when it fell in its recoil-and-fall motion (0x23), and plays its fall (0x29); then it lies down: step 3
   alive, step 2 dead (Licker_ChooseLieStepByHealth).
   Runs every frame it is in action 4, step 0; you see it hit the floor.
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
        t->pos[1] = ((Licker *)t)->floorY;
        Licker_SetMotion(t, 0x29, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_ChooseLieStepByHealth(t);
        }
        break;
    }
}

/* Action 5, step 0: the licker waits in its idle motion (the ceiling idle, 1, on the ceiling) until its enemy set is
   released (gEnemySets[].released: the room's script lets it into play). Then, on the player's machine that runs the
   room (the first owner of the room), it clears its hidden step (unkC2B) and the matching byte of its enemy set
   (D_0071A05A: byte 0x2A of each set's 0x60-byte record), tells the other players' machines it has come out (message
   0x32) and starts idling. Walls do not stop it and nothing can hit it while it waits (moveFlags 5).
   Runs every frame it is in action 5, step 0; you see it appear and start moving.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    }
}
void Licker_AfterHitStep(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 3, step 0: the licker flinches with one of its reaction motions: 0x1F plus the variant Licker_PickStepVariant
   chose (act[3]); then it goes on by its health (Licker_AfterHitStep).
   Runs every frame it is in action 3, step 0, after a light hit; you see it jerk back.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_AfterHitStep(t);
        }
        break;
    }
}


void Licker_LeaveRestingPoseStep(Thing *t);
extern f32 gEnemySpeeds[][3];

/* Action 1, step 8: the licker plays its idle motion once (the ceiling idle, 1, on the ceiling), then picks its next
   action. Pieces 0xA and 0xB (10 and 11) take it out of its resting crouch first (Licker_LeaveRestingPoseStep);
   Licker_ChooseNextAction and Licker_PickIdleStep start them when it was crouching.
   Runs every frame it is in action 1, step 8; you see it pause, then act.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_ChooseNextAction(t);
        }
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 9: the licker side-steps, to the side its variant says (act[3]: not 0 motion 0xB, 0 motion 0xA; which
   is left is not known yet), until its wait (2 to 5 seconds) ends, then picks its next action. Pieces 0xA and 0xB (10
   and 11) take it out of its resting crouch first.
   Runs every frame it is in action 1, step 9; you see it shuffle sideways.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_SideStepOppositeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        /* The side-step for its side. */
        if (t->act[3] != 0) {
            Licker_SetMotion(t, 0xB, 0.0f);
        } else {
            Licker_SetMotion(t, 0xA, 0.0f);
        }
        Actor_SetTrackRestartMarks(t);
        break;
    case 1:
        /* Wait over: pick the next action; meanwhile step at its row's walking speed. */
        if (--t->timer1 < 0) {
            Licker_ChooseNextAction(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 0: the licker idles (the ceiling idle, 1, on the ceiling). Each time the motion loops (answer 2) it
   uses up one of its idle loops; when they run out it picks an idle step. Someone it holds an interest of at least 250
   in (0xFA, out of 8191) makes it answer them (Licker_ReactToTarget). Pieces 0xA and 0xB (10 and 11) take it out of its
   resting crouch first.
   Runs every frame it is in action 1, step 0; you see it crouch and twitch.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        /* Pieces 0xA and 0xB: handled by the step that takes it out of its resting pose. */
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 4: the licker turns on the spot toward its target (motion 0xD when the target is to one side, 0xC the
   other), at most 585 a 60th of a second (585 x gFrameStep a frame: about 6.4 degrees a frame in play), until it nearly
   faces it (within 0x800 either side, about 11 degrees) or its wait ends; then it carries on with the step
   Licker_ChooseNextAction picked (kept in act[3]). Its animation does not move it. Pieces 0xA and 0xB (10 and 11) take
   it out of its resting crouch first.
   Runs every frame it is in action 1, step 4; you see it swing round to face you.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}
