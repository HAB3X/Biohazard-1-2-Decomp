/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter.c */
/* Gamma hunter (type 23), both games: idle, attack and swipe steps, the flinch by side, picking a random variant
   and setting step timers.

   Its actions are 1 moving, 2 attacking, 3 hurt and 4 down. One function runs each action and calls the step in act[1]
   from a table (the steps marked "not decompiled" have no C yet):
     Action 1 (GammaHunter_Move): 2 TurnInPlaceStep, 3 IdleStep, 5 SideStepTurnStep; 0, 1, 4, 6, 7 and 8 are not
       decompiled.
     Action 2 (GammaHunter_Attack): 0 BehindAttackStep, 3 GrabAttackStep, 5 GrabAttackOtherStep, 7 SwipeStep; 1, 2, 4
       and 6 are not decompiled.
     Action 3 (GammaHunter_Hurt): 0 Flinch, 1 FlinchBySide; 2 and 3 are not decompiled.
     Action 4 (GammaHunter_Down): 0 LieDownStep, 1 GetUpTurnedStep, 2 CollapseStep, 3 LieDownAgainStep, 4 GetUpStep,
       5 DieStep, 6 LieDownLastStep, 7 GetUpLastStep, 8 DieInWaterStep.
   Actions 3 and 4 and their first steps are here. File 2 checks HP before dispatching either action;
   File 1 checks it in the individual steps.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "enums/act_gamma_hunter.h"
#include "gamma_hunter_decls.h"
#ifdef VERSION_F2
#include "gamma_hunter_f2_names.h"
#endif

/* Action 1, step 3: idles (with the treading-water motion when it is in water) and, when the motion ends, chooses
   its next action toward its target.
   Where it sits: action 1 (GammaHunter_Move), step 3 in File 1, and row 1 of D_00718440, step 3 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 3, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 0, 0.0f);
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Action 2: runs the attack step the gamma hunter is in.
   Where it sits: action 2 in File 1, and row 2 of D_00718440 in File 2.
   File 1: Steps (jtbl_006D6280): 0 GammaHunter_BehindAttackStep, 1 GammaHunter_LungeFromWaterStep, 2
   GammaHunter_StepSwallowPull, 3 GammaHunter_GrabAttackStep, 4 GammaHunter_GrabSwallowFront, 5
   GammaHunter_GrabAttackOtherStep, 6 GammaHunter_GrabSwallowJump, 7 GammaHunter_SwipeStep. File 2: Steps
   (jtbl_006D6280): 0 GammaHunter_BehindAttackStep, 1 GammaHunter_LungeFromWaterStepF2, 2 GammaHunter_StepSwallowPull, 3
   GammaHunter_GrabAttackStep, 4 GammaHunter_GrabSwallowFront, 5 GammaHunter_GrabAttackOtherStep, 6
   GammaHunter_GrabSwallowJump, 7 GammaHunter_SwipeStep.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_Attack(Thing *t) {
    jtbl_006D6280[t->act[1]](t);
}

/* While it has a target, turns to the target's back and attacks with one motion, reaching as far as the target is
   tall (at most 2.5 times); then goes back to action 1, step 3.
   Where it sits: action 2 (GammaHunter_Attack), step 0 in File 1, and row 2 of D_00718440, step 0 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_BehindAttackStep(Thing *t) {
    Thing *p = t->target;
    f32 d;

    if (p != NULL) {
        t->noFloor = 1; /* it is not put on the floor */
        switch (t->act[2]) {
        case 0:
            t->act[2]++; /* on to the next piece */
            t->parts[33] &= 0xFE;
            t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)p->kind);
            GammaHunter_PlayMotion(t, 0xF, 0.0f);
            Sound_StartFromBank(t, VER(0x4D, 0x4E), 1);
            d = (*(f32 *)(*(u8 **)((u8 *)p->model + 0x844) + 0x34) - t->pos[1]) / 200.0f;
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: the first store
               at 0xC40 (0xC5C in File 2) as an integer address keeps the second from sharing its base. */
            *(f32 *)((s32)t + VER(0xC40, 0xC5C)) = d;
            if (d > 2.5f) {
                FIELD(t, f32, VER(0xC40, 0xC5C)) = 2.5f;
            }
            break;
        case 1:
            if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
                GammaHunter_StartAction(t, 1, 3);
            }
            break;
        }
    }
}

#ifndef VERSION_F2
/* Action 2, step 1: lunges out of the water at its target. When something lies between them it comes up 50 game units
   off that surface, 170 below the floor above the target, facing that surface, and lunges (motion 0x11), hitting with
   bank 0x4E from frame 16 for a few frames more (D_0023A838, by gOptionsHalfRate) and grabbing a target it can take
   (action 2, step 2). Then it springs back down under the water over 16 game frames (motion 0x12) and goes back to
   action 1, step 3; with nothing in the way it goes straight back.
   File 2 hits with bank 0x4F and also sets status bit 0x2000 when it grabs.
   Runs every frame it is in action 2 (GammaHunter_Attack), step 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_LungeFromWaterStep(Thing *t) {
    GammaAmbushView *v = (GammaAmbushView *)t;
    GammaReach reach = D_0023A838;
    Thing *target;
    s32 type;
    u8 kind;
    Vec3 hit;
    Vec3 normal;

    target = t->target;
    if (target == NULL) {
        return;
    }
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (Grid_ShortenSegment(
                t->pos, target->pos, &hit.x, &normal.x, -1, 0, &type)) {
            Vec3 zero = {0};
            Vec3 at;
            f32 h;

            at = *(Vec3 *)target->pos;
            at.y += 200.0f;
            h = Coll_GetFloorHeight(&at.x, &kind, 0xFF);
            t->pos[0] = hit.x + 50.0f * normal.x;
            t->pos[2] = hit.z + 50.0f * normal.z;
            t->pos[1] = h - 170.0f;
            t->rot[1] = Geom_HeadingTo(&normal.x, &zero.x);
        } else {
            GammaHunter_StartAction(t, 1, 3);
        }
        v->canGrab = 0;
        GammaHunter_PlayMotion(t, 0x11, 0.0f);
        break;
    case 1:
        t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            break;
        }
        if (!(t->layers[0].frame < 16.0f) && t->layers[0].frame < 16.0f + reach.v[gOptionsHalfRate[0]]) {
            v->bits &= ~1;
            Sound_StartFromBank(t, VER(0x4E, 0x4F), 1);
            break;
        }
        if (v->canGrab == 1 && Enemy_TakeTouchedAsTarget(t)) {
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000; /* File 2 also sets status bit 0x2000 */
#endif
            GammaHunter_StartAction(t, 2, 2);
        }
        break;
    case 2: {
        Vec3 d;

        t->act[2]++; /* on to the next piece */
        t->timer1 = 16 / gFrameStep;
        d = D_006D6310;
        flvecRotY(&d, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        v->step[0] = d.x / t->timer1;
        v->step[2] = d.z / t->timer1;
        v->step[1] = (t->waterY - 135.0f - t->pos[1]) / t->timer1;
        GammaHunter_PlayMotion(t, 0x12, 0.0f);
        break;
    }
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        if (--t->timer1 > 0) {
            Vec3_Add(t->pos, t->pos, v->step);
        }
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Action 2, step 2. Traces wall clearance behind its target, pulls into alignment over 5 ticks in motion 0x11, then
   retreats into the water in motion 0x12 before resuming action 1 or 3 by health.
   File 2 also sets status bit 0x2000.
   Where it sits: action 2 (GammaHunter_Attack), step 2 in File 1, and row 2 of D_00718440, step 2 in File 2.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_StepSwallowPull(Thing *t) {
    GammaPullView *gh = (GammaPullView *)t;
    Thing *target = t->target;
    f32 hitPos[3];
    f32 normal1[4];
    f32 probe[4];
    f32 normal2[4];
    union {
        Vec3 v;
        f32 q[4];
    } ofs;
    s32 hitFlags;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    t->noFloor = 1; /* it is not put on the floor */
#ifdef VERSION_F2
    t->enemyFlags |= 0x2000; /* File 2 also sets status bit 0x2000 */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x11, 18.0f);
        if (Grid_ShortenSegment(
                t->pos, target->pos, hitPos, normal1, -1, 0, &hitFlags) == 0) {
            return;
        }
        Vec3_Scale(probe, normal1, 200.0f);
        Vec3_Add(probe, probe, target->pos);
        if (Grid_ShortenSegment(
                target->pos, probe, hitPos, normal2, -1, 0, &hitFlags) == 0) {
            return;
        }
        Vec3_Scale(probe, normal1, 50.0f);
        gh->pullVel[0] = (hitPos[0] + probe[0] - t->pos[0]) / 5.0f;
        gh->pullVel[2] = (hitPos[2] + probe[2] - t->pos[2]) / 5.0f;
        t->timer1 = 5;
        break;
    case 1:
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        if (--t->timer1 >= 0) {
            t->pos[0] += gh->pullVel[0];
            t->pos[2] += gh->pullVel[2];
        }
        if (Actor_AdvanceMotionTracks((Enemy *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 16 / gFrameStep;
        ofs.v = D_006D6320;
        flvecRotY(&ofs.v.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        gh->pullVel[0] = ofs.v.x / (f32)t->timer1;
        gh->pullVel[2] = ofs.v.z / (f32)t->timer1;
        gh->pullVel[1] = (t->waterY - 135.0f - t->pos[1]) / (f32)t->timer1;
        GammaHunter_PlayMotion(t, 0x12, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((Enemy *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                GammaHunter_StartAction(t, 1, 3);
            } else {
                GammaHunter_StartAction(t, 3, 2);
            }
        }
        if (--t->timer1 >= 0) {
            Vec3_Add(t->pos, t->pos, gh->pullVel);
        }
        break;
    }
}
#endif

/* Action 2, step 7: swipes at the target with one attack motion and its hit sound, then goes back to action 1, step
   3.
   Where it sits: action 2 (GammaHunter_Attack), step 7 in File 1, and row 2 of D_00718440, step 7 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_SwipeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE;
        GammaHunter_PlayMotion(t, 0x10, 0.0f);
        Sound_StartFromBank(t, 0x6A, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    }
}

/* Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (not known what it is for) and runs the hurt step
   it is in.
   Where it sits: action 3 in File 1, and row 3 of D_00718440 in File 2.
   Steps (jtbl_006D62A0): 0 GammaHunter_Flinch, 1 GammaHunter_FlinchBySide, 2 GammaHunter_FinishFall, 3
   GammaHunter_KnockbackFlyStep.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_Hurt(Thing *t) {
#ifdef VERSION_F2
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
#endif
    gEnemySets[t->set].dead |= 0x10;
    jtbl_006D62A0[t->act[1]](t);
}

/* Action 3, step 0: flinches with one of two motions (a different pair in water), then chooses its next action.
   Where it sits: action 3 (GammaHunter_Hurt), step 0 in File 1, and row 3 of D_00718440, step 0 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, (t->act[3] & 1) + 0x1F, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, (t->act[3] & 1) + 0x1D, 0.0f);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Action 4, being down: runs the step the downed gamma hunter is in.
   Where it sits: action 4 in File 1, and row 4 of D_00718440 in File 2.
   Steps: None, listed at GammaHunter_Attack above.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_Down(Thing *t) {
#ifdef VERSION_F2
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
#endif
    jtbl_006D62B0[t->act[1]](t);
}

/* Action 4, step 0: lies on the ground until its wait ends and then gets up (action 4, step 1).
   In File 1 a negative starting timer makes it wait for the enemy set to restart instead.
   Where it sits: action 4 (GammaHunter_Down), step 0 in File 1, and row 4 of D_00718440, step 0 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_LieDownStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
#ifdef VERSION_F1
    if (t->hp <= 0) {
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0x25 || t->motion == 0x2A) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2C, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
#ifdef VERSION_F1
        if (t->timer1 < 0) {
            Enemy_StartReactionTimer(t);
            t->act[2] = 2;
            t->hp = 0; /* no health left */
        }
#endif
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_StartAction(t, 4, 1);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
#ifdef VERSION_F1
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            GammaHunter_StartAction(t, 4, 1);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
#endif
    case 5:
        t->act[2] = VER(2, 1);
        GammaHunter_PlayMotion(t, 0x2C, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Action 3, step 1: flinches with one of four motions, chosen by whether it is in water and by the side the hit
   came from, then chooses its next action.
   Where it sits: action 3 (GammaHunter_Hurt), step 1 in File 1, and row 3 of D_00718440, step 1 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_FlinchBySide(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->inWater != 0) {
            if (t->hitWhere == 0) {
                GammaHunter_PlayMotion(t, 0x23, 0.0f);
            } else {
                GammaHunter_PlayMotion(t, 0x24, 0.0f);
            }
        } else {
            if (t->hitWhere == 0) {
                GammaHunter_PlayMotion(t, 0x21, 0.0f);
            } else {
                GammaHunter_PlayMotion(t, 0x22, 0.0f);
            }
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/gamma_hunter/gamma_hunter_f2.c. */
/* Picks at random which of its two motion variants a step will use (in action 1 steps 0, 2, 6 and 7, and action 3
   step 0).
   Called by GammaHunter_SetStepTimers.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in gamma_hunter_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void GammaHunter_RollVariant(Thing *t) {
    if (t->act[0] == GAMMA_HUNTER_ACT_MOVE) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) & 1;
            break;
        case 6:
        case 7:
            t->act[3] = random_number(1) & 1;
            break;
        case 2:
            t->act[3] = random_number(1) & 1;
            break;
        }
    } else if (t->act[0] == GAMMA_HUNTER_ACT_HURT) {
        if (t->act[1] == 0) {
            t->act[3] = random_number(1) & 1;
        }
    }
}

/* Sets the timer a step starts with (the idle waits of action 1, how long it lies down in action 4, scaled by
   difficulty) and rolls its motion variant.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-sided case list in the
   original's compare order (2 and 5 last); the unkE store of the countdown families matches without tricks.
   Called by GammaHunter_ChooseAction, GammaHunter_Init, GammaHunter_StartAction and 2 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    switch (t->act[0]) {
    case GAMMA_HUNTER_ACT_MOVE:
        switch (t->act[1]) {
        case 0:
            t->timer1 = (random_number(1) & 1) + 1;
            break;
        case 1:
            t->timer1 = (random_number(1) % 0x12C + 0x12C) / gFrameStep;
            break;
        case 4:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 2:
        case 5:
            t->timer1 = (random_number(1) % 0x78 + 0x3C) / gFrameStep;
            break;
        }
        break;
    case GAMMA_HUNTER_ACT_DOWN:
        if (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6) {
            if (t->hp > 0) {
                t->timer1 = Enemy_RollWaitByDifficulty(
                    t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    }
    GammaHunter_RollVariant(t);
}
