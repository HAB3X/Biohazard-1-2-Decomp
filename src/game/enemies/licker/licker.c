/* BOTH GAMES | game > enemies > licker > licker.c */
/* The licker (enemy type 0): the skinless crawler that clings to floors, walls and ceilings and lashes out with its
   tongue. This file holds its moving action's switchboard, a few steps that need no file of their own, and the helpers
   that pick its answer to a target, its step timers and its first motion.

   How to read it: every enemy keeps what it is doing in act[0..3] (docs/GLOSSARY.md, "action"). act[0] is its action,
   act[1] the step of that action, act[2] the piece of that step (where it is inside it) and act[3] the step's variant
   (for example which side it steps to). posture says what it clings to: 0 the floor, 1 a wall, 2 the ceiling.

   File 1's tables (step_tables_f1.c):
     action 0  set up (Licker_Init)
     action 1  moving: 0 idle, 1 walk its route, 2 look around, 3 spin on the spot, 4 turn to face its target, 5 and 6
               chase, 7 side-step and turn, 8 idle then choose, 9 side-step the other way, 10 turn away, 11 back away,
               12 side-step and turn again, 13 crouch and wait, 14 jump down, 15 change surface, 16 turn to a surface,
               17 walk onto the ceiling, 18 walk to a goal, 19 rest while a flag is up, 20 reach for a goal, 21 glide to
               the pose another player's machine sent
     action 2  attacking: 0 close attack, 1 reach for its target, 2 pounce, 3 hold its target
     action 3  hurt: 0 flinch, 1 recoil, 2 recoil and fall, 3 knocked off its surface, 4 fall from its surface,
               5 recoil and fall (other form)
     action 4  down: 0 fall down, 1 get up, 2 collapse dead, 3 lie, 4 lie down, 5 get up (other side), 6 collapse
               dead (other side), 7 lie on its other side, 8 fade out
     action 5  hidden until its enemy set may start: 0 wait to come out, 1 come back from hiding, 2 drop in, 3 walk in,
               4 send a signal while hidden, 5 hide

   File 2 has its own copies of most steps (licker_steps_f2.c and the other _f2 files) and numbers many action 1 steps
   lower (it has no steps 9 and 10). Licker_ChooseNextAction and the helpers that start an action and a motion
   (licker_choose_and_start.c) are used by other enemies too: the alpha hunter, the tentacle tip and the scissortail.

   The "Runs every frame" lines give each step's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0. Frames are game frames, 30 a second in play; a count written N / gFrameStep is in
   60ths of a second (gFrameStep is 2 in play). Distances are game units; angles use 0x10000 for a full turn.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "talkcond.h"
#include "zone.h"
#include "options.h"
#include "task.h"
#include "actor_step.h"
#include "gamma_hunter_f1.h"
#include "shared_types.h"
#include "enemy_update.h"
#include "gamma_hunter.h"
#include "game_enemies_licker_decls.h"
#include "game_enemies_shared_types.h"
#include "enums/act_licker.h"

s32 Enemy_PickTarget(Thing *t, s32 a);
s32 S16_ClampAbs(s16 v, s16 lim);

extern u8 gFrameStep;

/* The licker's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[VER(0xD00, 0xD18) - 0xB0];
    f32 normal[3];           /* 0xD00 (File 2: 0xD18): the normal of the surface it holds on to */
    u8 padD0C[VER(0xD28, 0xD40) - VER(0xD0C, 0xD24)];
    f32 unkD28;              /* 0xD28 (File 2: 0xD40) */
} Licker;

s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* A character's motion layer (0x20 bytes from 0x1E4). */




void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Licker_AfterHitStep(Thing *t);
void Licker_ChooseLieStepByHealth(Thing *t);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
void Licker_PickIdleStep(Thing *t);
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChooseNextAction(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void Licker_PickStepVariant(Thing *t);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void consume_model_root_translation_delta(DrawObjFull *o, ModelMotion *a);
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
s8 Actor_AdvanceTrackAndEvaluate(DrawObjFull *o, u16 layer, f32 speed, s32 which);

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_move_and_heading_f2.c. */
/* Action 1, moving: what the licker does each frame while it is not attacking, hurt, down or hidden.
   It updates how interested it is in each player: on the ceiling it looks all round (0xFFFF), sensing players within
   200 game units plus unkD28 (a distance of its own, not named yet) outside its view; elsewhere within its sight angle,
   with its usual near range (unkBD0). The last number, 0x10, is passed on (not known yet). In steps 4 to 14 it also
   keeps its choice of target up to date: someone it holds an interest of at least 250 in (out of 8191). On a step's
   first frame it is drawn again at full colour (it may have been hidden or faded). Then it runs its step
   (gLickerMoveSteps). While idling, walking, looking around or crouching (steps 0, 1, 2 and 13) it drips blood.
   Runs every frame it is in action 1; you see it idle, crawl, turn and chase.
   Steps: the 22 in gLickerMoveSteps (step_tables_f1.c; the list is at the top of this file).
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in licker_move_and_heading_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_RunMovingAction(Thing *t) {
    f32 d;
    s32 a;
    s32 k;

    if (t->posture == 2) {
        d = 200.0f + ((Licker *)t)->unkD28;
        a = 0xFFFF;
    } else {
        d = t->unkBD0;
        a = t->sightAngle;
    }
    Enemy_UpdatePlayerInterest(t, t->sightRange, a, d, 0x10);
    if (t->act[1] >= 4 && t->act[1] < 15) {
        Enemy_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    gLickerMoveSteps[t->act[1]](t);
    k = t->act[1];
    if ((k >= 0 && k <= 2) || k == 0xD) {
        Enemy_DripBlood(t, &t->unkC37);
    }
}

/* Action 1, step 11: the licker backs away from its target, keeping its back to it, for 1 to 2 seconds (timer1), then
   picks its next move.

   Pieces:
     0  start the walk (motion 7)
     1  count down; turn so the target stays behind it (target angle + 180 degrees, at most its fast turn speed,
        turnSpeed2, a frame) and steer clear of edges and walls (Licker_SteerOffSurface)

   Runs every frame it is in action 1 (Licker_RunMovingAction), step 11 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_BackAwayStep(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 7, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            Licker_ChooseNextAction(t); /* backed away long enough */
        } else {
            /* Turn so its target stays behind it (0x8000 is half a turn), then keep off edges and walls. */
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->targetAngle + 0x8000, t->turnSpeed2);
            Licker_SteerOffSurface(t);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn1[t->speedRow].x);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Action 1, step 17: the licker walks (its walking motion, 7) until it clings to the ceiling (posture 2), then picks an
   idle step.

   Pieces:
     0  start the walk
     1  walk on until it is on the ceiling
     10, 11  it was resting: leave the resting pose first (Licker_LeaveRestingPoseStep)
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy (step 14) in licker_start_and_recoil_f2.c.

   Runs every frame it is in action 1 (Licker_RunMovingAction), step 17 in File 1, and action 1
   (Licker_RunMovingAction), step 14 in File 2.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_WalkOntoCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 7, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1: /* walk on until it clings to the ceiling */
        if (t->posture == 2) {
            Licker_PickIdleStep(t);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn1[t->speedRow].x);
        break;
    case 0xA:
    case 0xB: /* it was resting: leave that pose first */
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_move_and_heading_f2.c. */
/* Action 3, step 1: the licker reels back from a hit (its recoil motion, 0x22); you see it rock back. When the motion
   ends it shakes the hit off or goes down (Licker_AfterHitStep).
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in licker_move_and_heading_f2.c.

   Runs every frame it is in action 3 (Licker_RunHurtAction), step 1 in File 1, and row 1 of gLickerHurtStepsF2 in File
   2.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_RecoilStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x22, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_AfterHitStep(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Action 3, step 2: the licker reels back and falls (its recoil-and-fall motion, 0x23); you see it topple. When the
   motion ends it is down (action 4, step 0).
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in licker_start_and_recoil_f2.c.

   Runs every frame it is in action 3 (Licker_RunHurtAction), step 2 in File 1, and row 2 of gLickerHurtStepsF2 in File
   2.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_RecoilFallStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x23, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_ChangeAction(t, 4, 0);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4, step 3: the licker lies on the floor (its lying motion, 0x2C). Nothing can hit it and nobody aims at it
   while it lies.

   Pieces:
     0  start lying and forget every target. With no wait set (timer1 below 0) or no health left it is dead: it starts
        its set's reaction timer and goes to piece 2
     1  alive: count down timer1, then get up (step 1)
     2  dead: wait until its enemy set's timer reads 0xFF (the set's restart delay is over), then get up again (step 1):
     a dead licker comes back when its set restarts
     5  start lying at once, as a dead licker (piece 2)
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in licker_steps_f2.c.

   Runs every frame it is in action 4 (Licker_RunDownAction), step 3 in File 1, and row 3 of gLickerDownStepsF2 in File
   2.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_LieStep(Thing *t) {
    s16 n;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0: /* start lying; with no wait or no health it is dead (piece 2) */
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x2C, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0 || t->hp <= 0) {
            Enemy_StartReactionTimer(t);
            t->act[2] = 2;
            t->hp = 0; /* no health left */
        }
        break;
    case 1: /* alive: get up when the wait is over */
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            Licker_ChangeAction(t, 4, 1);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2: /* dead: wait for its enemy set's timer to read 0xFF */
        if (gEnemySetTimer[t->set] == 0xFF) {
            Licker_ChangeAction(t, 4, 1);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5: /* start lying at once, as a dead licker */
        t->act[2] = 2;
        Licker_SetMotion(t, 0x2C, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Action 4, step 4: the licker settles on the floor (its settling motion, 0x2D). When the motion ends it lies (step 7)
   or, with no health left, collapses dead (step 6) (Licker_ChooseLieStepByHealth).
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in licker_start_and_recoil_f2.c.

   Runs every frame it is in action 4 (Licker_RunDownAction), step 4 in File 1, and row 4 of gLickerDownStepsF2 in File
   2.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_LieDownStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x2D, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Licker_ChooseLieStepByHealth(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4, step 7: as Licker_LieStep, lying on its other side (its other lying motion, 0x30); it gets up by step 5.

   Pieces:
     0  start lying and forget every target; with no wait or no health it is dead (piece 2)
     1  alive: count down timer1, then get up (step 5)
     2  dead: wait until its enemy set's timer reads 0xFF, then step 5
     5  start lying at once, as a dead licker
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy in licker_steps_f2.c.

   Runs every frame it is in action 4 (Licker_RunDownAction), step 7 in File 1, and row 7 of gLickerDownStepsF2 in File
   2.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_LieOtherSideStep(Thing *t) {
    s16 n;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0: /* start lying; with no wait or no health it is dead (piece 2) */
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x30, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0 || t->hp <= 0) {
            Enemy_StartReactionTimer(t);
            t->act[2] = 2;
            t->hp = 0; /* no health left */
        }
        break;
    case 1: /* alive: get up when the wait is over */
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            Licker_ChangeAction(t, 4, 5);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 2: /* dead: wait for its enemy set's timer to read 0xFF */
        if (gEnemySetTimer[t->set] == 0xFF) {
            Licker_ChangeAction(t, 4, 5);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5: /* start lying at once, as a dead licker */
        t->act[2] = 2;
        Licker_SetMotion(t, 0x30, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 5, step 5: the licker is hidden and out of play: not drawn, not hit, not stopped by walls, not put on the
   floor, and its animation does not move it.
   Name: worked out from what it does.
   Runs every frame it is in action 5, step 5, while the licker waits out of sight (its hidden steps send it here).

   How the games differ: File 2 has its own copy in licker_steps_f2.c.

   Runs every frame it is in action 5 (Licker_RunHiddenAction), step 5 in File 1, and row 5 of gLickerHiddenStepsF2 in
   File 2.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_HideStep(Thing *t) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    t->moveFlags |= 0x1F;
    t->noFloor = 1; /* it is not put on the floor */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->visible = 0; /* not drawn */
}

/* After the licker falls down (action 4, step 0 or 4): with no health left it collapses dead (step 2 after step 0,
   step 6 after step 4); otherwise it lies there (step 3 or 7).

   Called by Licker_FallDownStep and Licker_LieDownStep when their fall motion ends; you see it lie still or collapse
   dead.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_ChooseLieStepByHealth(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            Licker_ChangeAction(t, 4, 2);
        } else if (t->act[1] == 4) {
            Licker_ChangeAction(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            Licker_ChangeAction(t, 4, 3);
        } else if (t->act[1] == 4) {
            Licker_ChangeAction(t, 4, 7);
        }
    }
}

/* Picks how the licker answers its target. It runs while the licker is moving about and has a target.
   It asks the game's shared reaction test (Enemy_ChooseAnswerToTarget)
   for an answer code, looking 300 game units all round from the ceiling, or 600 game units within an angle of 0x2AA8
   (about 60 degrees) elsewhere. Then:
   - 1: chase (step 5 or 6, a coin toss).
   - 2: side-step the other way or turn away (step 9 or 10). File 1 only.
   - 3, close: out of 16 tries, 4 side-step and turn again (step 12); 2 jump down from the ceiling (step 14; step 12
   when not on the ceiling); 2 a close attack, unless its last action was an attack; the rest crouch and wait (step 13).
   - 4: a close attack (Licker_ChooseCloseAttack).
   - anything else: by unkC27, a byte its enemy set gives it (not named yet): 6, turn to a surface (step 16) when it is
   not on the ceiling; 4, idle then choose (step 8); else crouch and wait (step 13).
   Returns the answer code (0 with no target). Returns -1 when it would start step 8 but is in step 8 already, so it
   carries on.
   Called by Licker_ChooseNextAction and Licker_ReactToTarget.
   Name: worked out from what it does.

   How the games differ: File 2 has no steps 9 and 10, so it does not answer code 2, and its later steps are numbered 3
   lower (12 -> 9, 13 -> 10, 14 -> 11, 16 -> 13).

   Games: Both games.
   Versions: Japanese. */
s32 Licker_PickResponseAction(Thing *t) {
    s32 code;
    s32 r;
    s32 range;
    f32 far;

    if (t->target == NULL) {
        return 0;
    }
    /* From the ceiling it looks all round (0x10000 is a full turn) but less far. */
    if (t->posture == 2) {
        far = 300.0f;
        range = 0x10000;
    } else {
        far = 600.0f;
        range = 0x2AA8;
    }
    code = (s8)Enemy_ChooseAnswerToTarget(t, range, 0x10, far);
    switch (code) {
    case 1: /* chase: step 5 or 6 */
        t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
        t->act[1] = (random_number(1) & 1) + 5;
        break;
#ifndef VERSION_F2
    case 2: /* side-step the other way or turn away: step 9 or 10 */
        t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
        t->act[1] = (random_number(1) & 1) + 9;
        break;
#endif
    case 3: /* close: a roll out of 16 picks side-step, jump down, attack or crouch */
        r = random_number(1) & 0xF;
        if (r < 4) {
            t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
            t->act[1] = VER(0xC, 9);
        } else if (r < 6) {
            t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
            if (t->posture == 2) {
                t->act[1] = VER(0xE, 0xB);
            } else {
                t->act[1] = VER(0xC, 9);
            }
        } else if (r < 8 && t->prevAct[0] != 2) {
            Licker_ChooseCloseAttack(t);
        } else {
            t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
            t->act[1] = VER(0xD, 0xA);
        }
        break;
    case 4: /* attack */
        Licker_ChooseCloseAttack(t);
        break;
    default: /* no clear answer: turn to a surface, idle then choose, or crouch and wait */
        t->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
        if (t->unkC27 == 6 && t->posture != 2) {
            t->act[1] = VER(0x10, 0xD);
        } else if (t->unkC27 == 4) {
            if (t->act[1] == 8) {
                return -1;
            }
            t->act[1] = 8;
        } else {
            t->act[1] = VER(0xD, 0xA);
        }
        break;
    }
    t->act[2] = 0; /* the new step from its start */
    t->act[3] = 0;
    return code;
}

/* Picks the variant of the step the licker is starting (act[3]). It runs when a step starts (Licker_SetStepTimers).

   - Moving (action 1): spinning (step 3) picks its direction at random. The side-steps and turns (steps 7, 9, 10 and
     12) go by which side its target is on.
   - Close attack (action 2, step 0): one of two forms at random.
   - Flinch (action 3, step 0): form 2 after one of six motions (its crouches 4 and 5, and 0x1A, 0x1B, 0x1D, 0x1E); else
     one of two at random.
   - Lying (action 4, steps 3 and 7): one of eight at random.

   Code note: the action 2 and action 3 cases end in "return" so it rebuilds exactly; the game plays the same.

   Called by Licker_SetStepTimers.
   How the games differ: File 2 has no steps 10 and 12 here.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Licker_PickStepVariant(Thing *t) {
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION) {
        switch (t->act[1]) {
        case 3:
            t->act[3] = random_number(1) & 1;
            break;
        case 7:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 9:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
#ifndef VERSION_F2
        case 10:
            if (t->targetAngle > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 12:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
#endif
        }
    } else {
        if (t->act[0] == LICKER_ACT_RUN_ATTACK_ACTION) {
            if (t->act[1] == 0) {
                t->act[3] = random_number(1) & 1;
                return;
            }
        }
        if (t->act[0] == LICKER_ACT_RUN_HURT_ACTION) {
            if (t->act[1] == 0) {
                s32 m = t->motion;

                if (m == 4 || m == 5 || m == 0x1A || m == 0x1B || m == 0x1D || m == 0x1E) {
                    t->act[3] = 2;
                    return;
                }
                t->act[3] = random_number(1) & 1;
                return;
            }
        }
        if (t->act[0] == LICKER_ACT_RUN_DOWN_ACTION) {
            if (t->act[1] == 3 || t->act[1] == 7) {
                t->act[3] = random_number(1) & 7;
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/enemy_steps_and_timers_f2.c. */
/* Sets how long the step the licker is starting lasts (timer1), then picks the step's variant. Times are written in
   60ths of a second and divided by gFrameStep (2 in play), so they come out in frames at 30 a second.
   Moving (action 1): idle (step 0) a random wait; walk the route and chase (1, 5) 2 to 10 seconds; look around (2) two
   or three looks; spin (3) a quarter to half a second; turn to face, turn away (4, 10) half a second to a second;
   chase, back away, crouch (6, 11, 13) 1 to 2 seconds; the side-steps (7, 9, 12) and resting (19) 2 to 5 seconds.
   Lying (action 4, steps 3 and 7): a wait set by the difficulty (Enemy_RollWaitByDifficulty, with the row in unkC2A, a
   byte of its set not named yet), or -1 (no end) for a dead licker.
   Called whenever a step starts (Licker_ChangeAction, Licker_ChooseNextAction, Licker_PickIdleStep and 2 others).
   Name: worked out from what it does.

   How the games differ: File 2 has its own copy, not decompiled yet.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    /* Each "random % N + M" below is between M and M + N - 1 60ths of a second (divided by gFrameStep: frames). */
    switch (t->act[0]) {
    case LICKER_ACT_RUN_MOVING_ACTION:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 5:
            t->timer1 = (random_number(1) % 480 + 120) / gFrameStep;
            break;
        case 2:
            t->timer1 = (random_number(1) & 1) + 2;
            break;
        case 3:
            t->timer1 = (random_number(1) % 15 + 15) / gFrameStep;
            break;
        case 4:
        case 10:
            t->timer1 = (random_number(1) % 30 + 30) / gFrameStep;
            break;
        case 6:
        case 11:
        case 13:
            t->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            break;
        case 7:
        case 9:
        case 12:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 19:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        }
        break;
    case LICKER_ACT_RUN_DOWN_ACTION:
        if (t->act[1] == 3 || t->act[1] == 7) {
            if (t->hp > 0) {
                t->timer1 = Enemy_RollWaitByDifficulty(
                    t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    }
    Licker_PickStepVariant(t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_move_and_heading_f2.c. */
/* Keeps the licker stuck to its floor, wall or ceiling. It traces a line from 50 game units out from the surface to 100
   units into it, along the surface's normal (the direction pointing straight out of it); only sideways: the height
   moves by one unit each way. When the line hits a surface the licker may cling to (a solid surface whose kind has the
   climbable bit: bits 1 and 0x100000), the licker is moved onto the point hit, one unit out.

   Called by Licker_ChangeSurfaceStep and Licker_FollowSurfaceEdge.
   How the games differ: File 2 has its own copy in licker_move_and_heading_f2.c.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_SnapToSurface(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    f32 from[3];
    Licker *licker = (Licker *)o;

    from[0] = o->pos[0] + 50.0f * licker->normal[0];
    from[1] = o->pos[1] + licker->normal[1];
    from[2] = o->pos[2] + 50.0f * licker->normal[2];
    to[0] = o->pos[0] - 100.0f * licker->normal[0];
    to[1] = o->pos[1] - licker->normal[1];
    to[2] = o->pos[2] - 100.0f * licker->normal[2];
    if (Grid_ShortenSegment(
            from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        Vec3_Add(o->pos, hit, licker->normal);
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    }
}

/* Starts the licker falling (for example dropping from the ceiling). In: the height to fall and the speed it starts
   with. It stores the speed and its pull down, gravity: gFrameStep, so 2 game units a frame faster each frame in play
   (kept in unkD0), and sets timer1 to the frames the fall takes, at least 1.

   Called by Licker_DropInStep, Licker_FallFromSurfaceStep, Licker_JumpDownStep and 2 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_StartFall(Thing *t, f32 height, f32 speed) {
    f32 accel = (f32)(u32)gFrameStep;

    ((Licker *)t)->fallSpeed = speed;
    t->unkD0 = accel;
    /* The frames to fall `height` from `speed` under that pull (the standard falling-distance sum). */
    t->timer1 = (s32)((speed + Math_SafeSqrt(speed * speed + 2.0f * accel * height)) / accel);
    if (t->timer1 == 0) {
        t->timer1 = 1;
    }
}

/* Moves the licker's animation on by one frame with two animation layers mixed (one layer is its main motion, the other
   the reach it is making): it runs the motion's events (sounds, effects), moves both layers on, mixes layer 0 in by its
   blend position (how far the mix has gone, kept in the layer record at unk1E4) and uses up the model's root movement
   (the distance the motion itself moves the licker). Returns layer 0's result (above 0 when that motion has ended).
   Called every frame by Licker_ReachForGoalStep and Licker_ReachForTargetStep; you see its reach blend smoothly into
   its body's movement.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 Licker_TickBlendedMotion(DrawObjFull *o, f32 speed) {
    u8 r;

    Actor_RunMotionEvents(o, speed);
    Actor_AdvanceTrackAndEvaluate(o, 0, speed, 1);
    advance_track_and_extract_motion(o, 1, speed);
    r = Actor_AdvanceTrackAndEvaluate(o, 0, speed, 0);
    Actor_BlendTracks(o, 0, ((ActorMotionTrack *)&o->unk1E4)->blendPos,
                                                              1.0f - ((ActorMotionTrack *)&o->unk1E4)->blendPos);
    consume_model_root_translation_delta(o, *(ModelMotion **)o->model);
    return r;
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Starts the first motion of a licker that has just been set up: a licker set up lying down (action 4) lies in its
   lying motion 0x2C (step 3) or 0x30 (other steps); any other starts in motion 0.

   Called by Licker_Init (still assembly; File 2's set-up, Licker_InitF2, calls its own copy) when the licker is set up
   as you enter the room.
   How the games differ: File 2 has its own copy in licker_start_and_recoil_f2.c.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Licker_StartFirstMotion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == LICKER_ACT_RUN_DOWN_ACTION) {
        if (t->act[1] == 3) {
            Enemy_StartMotion(t, 0x2C, z, z);
        } else {
            Enemy_StartMotion(t, 0x30, z, z);
        }
    } else {
        Enemy_StartMotion(t, 0, z, z);
    }
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
