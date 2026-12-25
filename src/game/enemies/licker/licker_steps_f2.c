/* FILE 2 ONLY | game > enemies > licker > licker_steps_f2.c */
/* Licker (type 0), File 2: the action dispatchers and the steps File 2 builds from its own copy of the code.

   File 2's steps (its action tables start at gLickerActions):
     Action 1, moving (Licker_RunMovingAction, in licker_move_and_heading_f2.c): 0 Licker_IdleStep, 2 LookAroundStep,
       3 SpinStep, 4 TurnToFaceTargetStep, 5 ChaseWalkStep, 6 ChaseRunStep, 7 SideStepTurnStep, 8 IdleThenChooseStep,
       9 SideStepTurnRepeatStep, 10 CrouchWaitStep, 11 JumpDownStep, 14 WalkOntoCeilingStep, 15 GlideToSavedPointStep.
     Action 2, attacking (Licker_RunAttackAction): 0 MeleeAttackStep, 1 ReachForTargetStep.
     Action 3, hurt (Licker_RunHurtAction): 0 Flinch, 1 RecoilStep, 2 RecoilFallStep, 4 FallFromSurfaceStep.
     Action 4, down or dead (Licker_RunDownAction): 0 FallDownStep, 1 ReviveStep, 3 LieStep, 4 LieDownStep,
       5 ReviveOtherSideStep, 7 LieOtherSideStep, 8 FadeOutStep.
     Action 5, hidden (Licker_RunHiddenAction): 0 to 3 do nothing, 4 HiddenSignalStep, 5 HideStep.
   The licker's own opener, with File 1's numbers and the idea of the steps, is in licker.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "item.h"
#include "talkcond.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "vu0.h"
#include "hit_shapes_decls.h"
#include "game_enemies_licker_decls.h"

extern f32 gEnemySpeeds[][3];

s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorD *a);
void Licker_SetMotionF2(ActorD *a, s32 motion, f32 start);
void Licker_ChooseNextAction(ActorD *a);
void Licker_LeaveRestingPoseStep(ActorD *a);

extern EnemySet gEnemySets[];
void Sound_StartFromBank(ActorD *a, s32 x, s32 y);
void Licker_AfterHitStep(ActorD *a);
void Licker_StartActionSavingOld(ActorD *a, s32 x, s32 y);
void Enemy_ForgetTargets();
extern u8 gFrameStep;
void Enemy_SendChangedMessage(ActorD *a, s32 action);

s16 S16_ClampAbs(s16 v, s16 limit);
/* Action 1 (moving about), step 7: the licker side-steps round its target. You see it crawl sideways (motion 10 when
   act[3], the step's variant, is set; else motion 11, the other side) while it turns to keep facing you, until its
   time (timer1) runs out; then it picks its next move. Pieces 10 and 11 first stand it up from its resting crouch
   (Licker_LeaveRestingPoseStep).
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 7.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_SideStepTurnStep(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->act[3] != 0) {
            Licker_SetMotionF2(a, 0xA, 0.0f);
        } else {
            Licker_SetMotionF2(a, 0xB, 0.0f);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Licker_ChooseNextAction(a);
        } else {
            /* Turn toward the target (unkBF4: its direction from the licker's heading), at most its turn speed a
               frame (unkBF6). */
            a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
        }
        /* Play the animation on at its walking speed (the row of gEnemySpeeds its speedRow, unkBB8 byte 1, names). */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(a);
        break;
    }
}

/* Action 1 (moving about), step 9 in File 2's table (File 1's copy is its step 12): the licker side-steps round its
   target again. You see it crawl sideways (motion 10 or 11, by act[3]) while turning to face you until its time runs
   out, then it picks its next move. The same code as step 7: the original has it twice.
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 9.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_SideStepTurnRepeatStep(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->act[3] != 0) {
            Licker_SetMotionF2(a, 0xA, 0.0f);
        } else {
            Licker_SetMotionF2(a, 0xB, 0.0f);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Licker_ChooseNextAction(a);
        } else {
            /* Turn toward the target (unkBF4), at most its turn speed (unkBF6) a frame. */
            a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
        }
        /* Play the animation on at its walking speed (its gEnemySpeeds row). */
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(a);
        break;
    }
}

/* Action 1 (moving about), step 15: online, the licker glides to the place and heading another player's console sent
   for it (the message stored them in its slide values, enemy.h's slide members), so it looks the same on every
   screen. Over 20 frames (two thirds of a second at 30 a second) it moves an equal part of the way each frame in its
   walking motion (6), or its running motion (7) when the message marks a long slide (slideRun: over 200 game units).
   Then it takes the sent place, heading, action and timers.
   Runs every frame it is in action 1 (Licker_RunMovingAction), step 15.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_GlideToSavedPointStep(ActorD *a) {
    a->moveFlags = 5; /* for this frame: walls do not stop it (1), nothing can hit it (4) */
    a->unkC9E = 1; /* skipRootMotion: its animation does not move it this frame */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        /* slideTime (unkCD4) 20 frames; the whole move (slideStep, unkCC8) and turn (slideTurn, unkCD8) become a
           part for each frame. */
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) { /* slideRun */
            Licker_SetMotionF2(a, 7, 0.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else {
            Licker_SetMotionF2(a, 6, 0.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        /* At the end: the sent place, heading (slideHeading, unkCD6), action (slideAct, unkCDA to unkCDD) and timers
           (slideTimer0 and slideTimer1, unkCDE and unkCE0). */
        if (--a->unkCD4 <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)((SavedTargetThing *)a)->savedPos;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Action 2 (attacking): runs every frame the licker attacks, and runs its attack step (act[1]). On a step's first
   frame it is drawn at full colour.
   Runs every frame it is in action 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_RunAttackAction(ActorD *a) {
    /* A step's first frame: drawn, its colour (unkCE4 to unkCE7: red, green, blue, see-through) at full (0xFF); the
       model part its room names (params[0], unkBC4 byte 0) hidden (0; set-up shows every part with 1). */
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->partShown[a->unkBC4.byte[0]] = 0;
    }
    gLickerAttackStepsF2[a->act[1]](a);
}

/* Action 2 (attacking), step 0: the licker slashes at a target in reach. You see one of its two close attacks and
   hear its cry: motion 0x18 with sound 4 when act[3] (the variant) is set, else motion 0x19 with sound 5. Its attack
   may touch someone while the motion plays; then it picks its next move.
   Runs every frame it is in row 0 of gLickerAttackStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_MeleeAttackStep(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->contactFlags &= 0xFE; /* mark 1 off: its attack may touch someone now */
        if (a->act[3] != 0) {
            Licker_SetMotionF2(a, 0x18, 0.0f);
            Sound_StartFromBank(a, 4, 1);
        } else {
            Licker_SetMotionF2(a, 0x19, 0.0f);
            Sound_StartFromBank(a, 5, 1);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, gEnemySpeedsColumn2[a->unkBB8.byte[1]][0]) > 0) {
            a->contactFlags |= 1; /* the attack is over: it touches nothing more */
            Licker_ChooseNextAction(a);
        }
        break;
    case 0xC: /* piece 12 (asked for from its resting crouch): start the step again at piece 0 */
        a->act[2] = 0;
        break;
    }
}

/* Action 3 (hurt): runs every frame the licker reacts to a hit, and runs its hurt step (act[1]). With no health left
   nothing can hit it. Its enemy set is marked hurt (mark 0x10 of the set's dead byte). On a step's first frame it is
   drawn at full colour.
   Runs every frame it is in action 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_RunHurtAction(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[a->set].dead |= 0x10; /* its set: hurt */
    /* A step's first frame: drawn at full colour (unkCE4 to unkCE7), the model part its room names hidden. */
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->partShown[a->unkBC4.byte[0]] = 0;
    }
    gLickerHurtStepsF2[a->act[1]](a);
}

/* Action 3 (hurt), step 0: after a light hit. You see the licker flinch: one of its flinch motions, 0x1F, 0x20 or
   so on by the variant in act[3]. When it ends it goes on after the hit (Licker_AfterHitStep).
   Runs every frame it is in row 0 of gLickerHurtStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_Flinch(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(a, a->act[3] + 0x1F, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Licker_AfterHitStep(a);
        }
        break;
    }
}

/* Action 4 (down or dead): runs every frame the licker is down, and runs its down step (act[1]). With no health left
   nothing can hit it. On a step's first frame it is drawn at full colour and lined up as on the floor.
   Runs every frame it is in action 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_RunDownAction(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkBB8.byte[3] = 0; /* posture (the byte at 0xBBB): on the floor */
        /* full colour (unkCE4 to unkCE7); the model part its room names hidden */
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->partShown[a->unkBC4.byte[0]] = 0;
    }
    gLickerDownStepsF2[a->act[1]](a);
}

/* Action 4 (down), step 0: the licker hits the floor. You see it fall flat (motion 0x29), then it lies there (step
   3) or, with no health left, collapses dead (step 2). After the recoil-and-fall (motion 0x23) it is turned half
   round first (0x8000, half of a full turn) so it lies the way it fell. It is put at the height of the surface under
   it (unkD44).
   Runs every frame it is in row 0 of gLickerDownStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_FallDownStep(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->motion == 0x23) {
            a->rot[1] += 0x8000;
        }
        a->pos[1] = *(f32 *)&a->unkD44;
        Licker_SetMotionF2(a, 0x29, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            if (a->hp > 0) {
                Licker_StartActionSavingOld(a, 4, 3);
            } else {
                Licker_StartActionSavingOld(a, 4, 2);
            }
        }
        break;
    }
}

/* Action 4 (down), step 3: the licker lies on the floor, forgetting whom it was after; nothing can hit or aim at it.
   You see it lie still (motion 0x2C) until its wait (timer1) runs out; then it gets up (step
   1). Piece 5 starts it lying without the first piece's forgetting.
   Runs every frame it is in row 3 of gLickerDownStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_LieStep(ActorD *a) {
    s16 left;

    a->unkCB0 |= 0x201; /* enemyFlags: players' aim skips it (1); partners too (0x200) */
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(a, 0x2C, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_ForgetTargets(a);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Licker_StartActionSavingOld(a, 4, 1);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        a->act[2] = 1;
        Licker_SetMotionF2(a, 0x2C, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Action 4 (down), step 7: as Licker_LieStep, lying on its other side (motion 0x30); it gets up by step 5. It forgets
   whom it was after, and nothing can hit or aim at it.
   Runs every frame it is in row 7 of gLickerDownStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_LieOtherSideStep(ActorD *a) {
    s16 left;

    a->unkCB0 |= 0x201; /* enemyFlags: players' aim skips it (1); partners too (0x200) */
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Licker_SetMotionF2(a, 0x30, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_ForgetTargets(a);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Licker_StartActionSavingOld(a, 4, 5);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        a->act[2] = 1;
        Licker_SetMotionF2(a, 0x30, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Action 4 (down), step 8: a dead licker that comes back later fades away. You see its body fade out over one second;
   then it is hidden (action 5, step 1), its enemy set records that, and online the other players are told.
   Runs every frame it is in row 8 of gLickerDownStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_FadeOutStep(ActorD *a) {
    s16 span;
    u8 fade;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x201; /* enemyFlags: players' aim skips it (1); partners too (0x200) */
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->hp = 0; /* no health left */
        span = 60 / gFrameStep; /* 60 60ths: one second */
        a->timer0 = span;
        a->timer1 = span;
        break;
    case 1:
        if (--a->timer1 <= 0) {
            Licker_StartActionSavingOld(a, 5, 1);
            a->unkC48 = 2; /* hidden step 1 (stored as step + 1) in a byte of its own (0xC48) */
            gEnemySets[a->set].hiddenStep = 2; /* and in its enemy set */
            Enemy_SendChangedMessage(a, 0x32); /* online: message 0x32 sends its hidden step */
        } else {
            /* Fade: colour and see-through fall from 255 to 0 as the second runs out. */
            fade = a->timer1 * 255 / a->timer0;
            a->unkCE6 = fade;
            a->unkCE5 = fade;
            a->unkCE4 = fade;
            a->unkCE7 = fade;
        }
        break;
    }
    Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
}

/* Action 5 (hidden): runs every frame the licker is out of play (waiting to appear, or dead and waiting to come back),
   and runs its hidden step (act[1]). Nothing can hit or aim at it and the game does not put it on the floor. On a
   step's first frame its colour goes back to full.
   Runs every frame it is in action 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_RunHiddenAction(ActorD *a) {
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkBBC.byte[1] = 1; /* noFloor (0xBBD): it is not put on the floor */
    a->unkCB0 |= 0x301; /* enemyFlags: players' aim skips it (1), partners too (0x200), and 0x100 (not known yet) */
    /* A step's first frame: full colour (unkCE4 to unkCE7); the model part its room names hidden. */
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->partShown[a->unkBC4.byte[0]] = 0;
    }
    gLickerHiddenStepsF2[a->act[1]](a);
}

/* Action 5, step 0 (File 2): does nothing. File 1 uses this step to wait for the room to release the licker.
   Runs every frame it is in row 0 of gLickerHiddenStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_HiddenStepEmpty(ActorD *a) {
}

/* Action 5, step 1 (File 2): does nothing.
   Runs every frame it is in row 1 of gLickerHiddenStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_HiddenStepEmptyOne(void) {
}

/* Action 5, step 2 (File 2): does nothing.
   Runs every frame it is in row 2 of gLickerHiddenStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_HiddenStepEmptyTwo(void) {
}

/* Action 5, step 3 (File 2): does nothing.
   Runs every frame it is in row 3 of gLickerHiddenStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_HiddenStepEmptyThree(void) {
}

/* Action 5 (hidden), step 5: the licker is hidden and out of play for good: not drawn and not hit. A licker enters it
   after its showing in Licker_HiddenSignalStep.
   Runs every frame it is in row 5 of gLickerHiddenStepsF2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_HideStep(ActorD *a) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, its animation's move unscaled, and
       mark 0x10 (its use not known yet) */
    a->moveFlags |= 0x1F;
    a->unkBBC.byte[1] = 1; /* noFloor (0xBBD): it is not put on the floor */
    a->unkC9E = 1; /* skipRootMotion (0xC9E): its animation does not move it */
    a->visible = 0; /* not drawn */
}

#pragma push
/* Code note: the original was built with one compiler setting off here (match: common-subexpression removal off, so
   field addresses are not kept in saved registers, as in the shared copy); the pragma line switches it off so the
   rebuilt code is the same. */
#pragma opt_common_subs off
/* Places and turns the licker for drawing each frame, so you see it where it is, turned the right way and flat on its
   wall or ceiling. It builds its matrix (the table of 16 numbers the game draws a model with: its turn and its place)
   from its rotation and the tilt of the surface it holds, moves it by its own movement and the outside push stored
   for this frame, and clears both.
   Called by Licker_AlignAndMove, Licker_ApplyTiltAndMove, Licker_FollowSurfaceEdge and Licker_StepOntoWallAhead.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_BuildMatrixAndMove(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->posture) {
        flQuatCnv(&FIELD(t, f32, 0xD30), q); /* its tilt to the surface (at 0xD30) */
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &t->pushLocal[0], m);
    t->pos[0] += v[0] + t->pushWorld[0];
    t->pos[1] += v[1] + t->pushWorld[1];
    t->pos[2] += v[2] + t->pushWorld[2];
    t->pushLocal[2] = 0.0f;
    t->pushLocal[1] = 0.0f;
    t->pushLocal[0] = 0.0f;
    t->pushWorld[2] = 0.0f;
    t->pushWorld[1] = 0.0f;
    t->pushWorld[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

#pragma pop
