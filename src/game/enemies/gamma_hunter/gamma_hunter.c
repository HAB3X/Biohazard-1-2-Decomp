/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter.c */
/* Gamma hunter (type 23), both games: idle, attack and swipe steps, the flinch by side, picking a random variant
   and setting step timers.

   Its actions are 1 moving, 2 attacking, 3 hurt and 4 down. One function runs each action and calls the step in act[1]
   from a table (step_tables_f1.c and step_tables_f2.c):
     Action 1 (GammaHunter_Move): 0 IdleCycle, 1 WalkRoute, 2 TurnInPlaceStep, 3 IdleStep, 4 ChaseTarget, 5
       SideStepTurnStep, 6 and 7 LeapStep, 8 GlideToSavedSpot (File 2: 6 LeapStep, 7 GlideToSavedSpot).
     Action 2 (GammaHunter_Attack): 0 BehindAttackStep, 1 LungeFromWaterStep, 2 StepSwallowPull, 3 GrabAttackStep, 4
       GrabSwallowFront, 5 GrabAttackOtherStep, 6 GrabSwallowJump, 7 SwipeStep.
     Action 3 (GammaHunter_Hurt): 0 Flinch, 1 FlinchBySide, 2 FinishFall, 3 KnockbackFlyStep.
     Action 4 (GammaHunter_Down): 0 LieDownStep, 1 GetUpTurnedStep, 2 CollapseStep, 3 LieDownAgainStep, 4 GetUpStep,
       5 DieStep, 6 LieDownLastStep, 7 GetUpLastStep, 8 DieInWaterStep.
   File 2's copies of action 4's steps 2, 3, 5, 6 and 8 still have address names. File 2 makes a hunter with no
   health unhittable in the hurt and down actions themselves; File 1 does it in each step.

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

/* Action 1, step 3: the gamma hunter stands still (treading water when it swims) for one play of its idle motion, then
   chooses its next action toward its target.
   Motions: 0 the idle on land, 3 the one in water.
   Runs every frame it is in action 1, step 3 (both games); you see it pause before it acts.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Action 2, attacking: runs the attack step the gamma hunter is in, from the table jtbl_006D6280 (its list of attack
   steps; the step list is at the top of this file).
   Runs every frame it is in action 2 (from the hunter's action table); you see it leap, grab or swipe.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_Attack(Thing *t) {
    jtbl_006D6280[t->act[1]](t);
}

/* Action 2, step 0: the gamma hunter turns to face its target and leaps up at it in one attack motion (0xF), with its
   attack sound (0x4D in File 1, 0x4E in File 2). The leap's upward move is stretched to reach the target's head: the
   head's height above the hunter divided by 200 game units, at most 2.5 times (GammaHunter_ApplyRootMotion uses it).
   When the motion ends it idles (action 1, step 3).
   Runs every frame it is in action 2, step 0, while it has a target; you see it spring at you.
   Name: worked out from what it does (the symbol list's first guess, the target's back, was wrong: it faces the
   target).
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
            /* Its attack can hurt again (bit 0 of its contact byte off). */
            t->parts[33] &= 0xFE;
            /* Turns to face the target. */
            t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)p->kind);
            GammaHunter_PlayMotion(t, 0xF, 0.0f);
            Sound_StartFromBank(t, VER(0x4D, 0x4E), 1);
            /* How far up to stretch the leap: the target's head height (from its model) above the hunter, over 200. */
            d = (*(f32 *)(*(u8 **)((u8 *)p->model + 0x844) + 0x34) - t->pos[1]) / 200.0f;
            /* Kept as the stretch (unkC40), at most 2.5. Code note: the first store is written through a plain
               address so it rebuilds the original exactly; the game plays the same. */
            *(f32 *)((s32)t + VER(0xC40, 0xC5C)) = d;
            if (d > 2.5f) {
                FIELD(t, f32, VER(0xC40, 0xC5C)) = 2.5f;
            }
            break;
        case 1:
            if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
                GammaHunter_StartAction(t, 1, 3);
            }
            break;
        }
    }
}

#ifndef VERSION_F2
/* Action 2, step 1: the gamma hunter lunges out of the water at a player on the bank. It surfaces at the edge between
   them, 50 game units out from it and 170 game units below the floor the player stands on (found from 200 above the
   player), facing the edge, and lunges (motion 0x11). From animation frame 16, for 2 animation frames in play (1 at 60
   a second; D_0023A838 by gOptionsHalfRate, the game's half-rate switch) its attack can hurt and it plays sound 0x4E.
   If it touches a player it can take, it grabs them (action 2, step 2). Then it sinks back over 16 60ths of a second (8
   frames) to 135 game units under the water's surface, 75 back (motion 0x12), and idles (action 1, step 3). With
   nothing between them it goes straight back to idling.
   Runs every frame it is in action 2, step 1; you see it burst out of the water at you.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, GammaHunter_LungeFromWaterStepF2, which plays sound 0x4F and sets enemy
   flag 0x2000 when it grabs. The VERSION_F2 lines below never build here.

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
        /* The edge between it and the target (a line test: 0 when nothing is in the way). */
        if (Grid_ShortenSegment(
                t->pos, target->pos, &hit.x, &normal.x, -1, 0, &type)) {
            Vec3 zero = {0};
            Vec3 at;
            f32 h;

            at = *(Vec3 *)target->pos;
            /* The floor the target stands on, found from 200 game units above it. */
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
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            break;
        }
        if (!(t->layers[0].frame < 16.0f) && t->layers[0].frame < 16.0f + reach.v[gOptionsHalfRate[0]]) {
            /* Its attack can hurt (bit 0 of its contact byte off). */
            v->bits &= ~1;
            Sound_StartFromBank(t, VER(0x4E, 0x4F), 1);
            break;
        }
        if (v->canGrab == 1 && Enemy_TakeTouchedAsTarget(t)) {
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone */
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
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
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
/* Action 2, step 2: after its lunge from the water caught a player, the gamma hunter drags the player into the water.
   It finds the edge between it and the player and the wall up to 200 game units behind the player, slides to 50 game
   units out from that wall over 5 frames (motion 0x11, the pull, started at animation frame 18), then sinks back over
   16 60ths of a second (8 frames) to 135 game units under the water's surface, 75 game units back (D_006D6320; motion
   0x12). Then it idles (action 1, step 3), or falls down (action 3, step 2) if it has no health.
   File 2 also sets enemy flag 0x2000 while it holds someone (what the flag does is not known yet).
   Runs every frame it is in action 2, step 2; you see it pull you under.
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
    t->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x11, 18.0f);
        /* The edge between it and the player (a line test: 0 when nothing is in the way). */
        if (Grid_ShortenSegment(
                t->pos, target->pos, hitPos, normal1, -1, 0, &hitFlags) == 0) {
            return;
        }
        /* The wall up to 200 game units behind the player. */
        Vec3_Scale(probe, normal1, 200.0f);
        Vec3_Add(probe, probe, target->pos);
        if (Grid_ShortenSegment(
                target->pos, probe, hitPos, normal2, -1, 0, &hitFlags) == 0) {
            return;
        }
        /* Its pull: to 50 game units out from that wall, in 5 equal moves. */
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        /* Sink back over 16 60ths of a second, 75 game units back and down to 135 below the surface. */
        t->timer1 = 16 / gFrameStep;
        ofs.v = D_006D6320;
        flvecRotY(&ofs.v.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        gh->pullVel[0] = ofs.v.x / (f32)t->timer1;
        gh->pullVel[2] = ofs.v.z / (f32)t->timer1;
        gh->pullVel[1] = (t->waterY - 135.0f - t->pos[1]) / (f32)t->timer1;
        GammaHunter_PlayMotion(t, 0x12, 0.0f);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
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

/* Action 2, step 7: the gamma hunter swipes at the target close in front of it (motion 0x10) with its swipe sound
   (0x6A), then idles (action 1, step 3).
   Runs every frame it is in action 2, step 7; you see it lash out at you.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_SwipeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Its attack can hurt again (bit 0 of its contact byte off). */
        t->contactFlags &= 0xFE;
        GammaHunter_PlayMotion(t, 0x10, 0.0f);
        Sound_StartFromBank(t, 0x6A, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    }
}

/* Action 3, being hurt: marks its enemy set as hurt this frame and runs the hurt step it is in, from the table
   jtbl_006D62A0 (0 Flinch, 1 FlinchBySide, 2 FinishFall, 3 KnockbackFlyStep).
   The mark is bit 0x10 of the set's dead byte: the game clears it before every enemy's update, and the computer
   partners' fighting plans read it to see the enemy reeling.
   Runs every frame it is in action 3; you see it flinch, fall or fly back.
   Name: worked out from what it does.

   How the games differ: File 2 first makes a hunter with no health left unhittable.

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

/* Action 3, step 0: the gamma hunter flinches with one of two motions picked at random (0x1D or 0x1E on land, 0x1F or
   0x20 in water), then chooses its next action.
   Runs every frame it is in action 3, step 0, after a light hit; you see it recoil.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Action 4, down: runs the step the knocked-down gamma hunter is in, from the table jtbl_006D62B0 (the step list is at
   the top of this file).
   Runs every frame it is in action 4; you see it lie, get up or die.
   Name: worked out from what it does.

   How the games differ: File 2 first makes a hunter with no health left unhittable.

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

/* Action 4, step 0: the gamma hunter lies on the ground (motion 0x2C) until its wait ends, then gets up (action 4, step
   1). It forgets its targets, and players and partners do not aim at it.
   If it fell in motion 0x25 or 0x2A it is first turned half round (0x8000, half of the full turn 0x10000), so it lies
   the way it fell.
   File 1: a negative wait marks it dead: it waits instead until its enemy set's timer is off (0xFF, when the set's
   restart delay has run out), then gets up.
   Piece 5 starts its lying motion again: GammaHunter_Init starts it there when the hunter enters the room already
   knocked down or dead.
   Runs every frame it is in action 4, step 0; you see it lie still.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
#ifdef VERSION_F1
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            GammaHunter_StartAction(t, 4, 1);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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

/* Action 3, step 1: the gamma hunter flinches with one of four motions, by whether it swims and by the side the hit
   came from (hitWhere 0 in front, 1 behind): 0x21 / 0x22 on land, 0x23 / 0x24 in water; then it chooses its next
   action.
   Runs every frame it is in action 3, step 1, after a medium hit; you see it reel.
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
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/gamma_hunter/gamma_hunter_f2.c. */
/* Picks at random (a coin toss: random_number(1) & 1) which of its two motion variants a step will use, in action 1
   steps 0, 2, 6 and 7, and action 3 step 0.
   Called by GammaHunter_SetStepTimers whenever a step starts; you see it turn left or right, or flinch one way or the
   other.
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

/* Sets the wait a step starts with, then rolls its motion variant (GammaHunter_RollVariant).
   Action 1: step 0 idles 1 or 2 plays of its idle; step 1 walks 5 to 10 seconds (300 to 599 60ths); step 4 chases 2 to
   5 seconds (120 to 299 60ths); steps 2 and 5 turn 1 to 3 seconds (60 to 179 60ths). Action 4: steps 0, 3 and 6 lie a
   time picked by difficulty (Enemy_RollWaitByDifficulty, with the row in unkC2A, a byte of its set not named yet), or
   -1 (stay down) when it has no health.
   Called whenever a step starts (GammaHunter_ChooseAction, GammaHunter_StartAction, GammaHunter_StartMoving,
   GammaHunter_Init and GammaHunter_Update); you see how long it walks or lies.
   Code note: the case order follows the original so it rebuilds exactly.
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
