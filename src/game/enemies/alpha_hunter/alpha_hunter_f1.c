/* FILE 1 ONLY | game > enemies > alpha hunter > alpha_hunter_f1.c */
/* The alpha hunter, MA-124 (enemy type 22): the steps of its move, attack, hurt, down and reset actions that
   File 1 keeps in this file.

   t->act[0] is its action, t->act[1] the step of that action and t->act[2] where in the step it is. Which function
   runs each step here:

     action 1, moving     step 1 AlphaHunter_Roam, 3 AlphaHunter_ChaseTarget, 6 AlphaHunter_HopForward
     action 2, attacking  step 1 AlphaHunter_MidRangeAttack, 3 AlphaHunter_AttackUnarmedTarget,
                          5 AlphaHunter_CloseAttack
     action 3, hurt       step 2 AlphaHunter_RecoverFromHit, 3 AlphaHunter_HopFromHit,
                          7 AlphaHunter_HopFromHitThenKnockDown
     action 4, down       step 4 AlphaHunter_FadeOutAndRelocate
     action 5, hidden     step 3 AlphaHunter_WaitForEventFlag
   (Action 1's step 4, AlphaHunter_ApproachTarget, and action 5's step 2, AlphaHunter_AppearAfterDelay, are in
   alpha_hunter_approach.c.)

   The steps of action 1 are in one table and those of the later actions in the tables after it. How it chooses a step
   and changes its motion is in src/game/enemies/alpha_hunter/alpha_hunter_choose_and_aim.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count frames, 30 a second in play. A count written as 30 / gFrameStep or 60 / gFrameStep is a time in 60ths
   of a second turned into frames (gFrameStep is 2 at 30 frames a second): 30 / gFrameStep is half a second.
   Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "enemy.h"
#include "alpha_hunter.h"
#include "hit_shapes.h"
#include "actor_step.h"
#include "caterpillar.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "hit_shapes_decls.h"
#include "motionm.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "game_enemies_alpha_hunter_file_types.h"


/* Where an enemy comes back after it died. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

extern f32 D_00239E3C;          /* the pull of gravity on a hop */
extern AlphaSpeedRow gEnemySpeeds[];

void Enemy_SendChangedMessage(Thing *t, s32 a);
void AlphaHunter_ClearAim();
s32 AlphaHunter_TryStartAttack(Thing *t);
void Enemy_ForgetTargets(Thing *t);
RelocRecord *Epp_LookUpRespawnPoint(u16 a, u16 b, u16 slot);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
s16 Enemy_RollWaitFrames(u8 row);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
s32 Enemy_PickTarget(Thing *t, s32 range);
s32 Enemy_TurnBy(Actor *t, s16 diff, s16 step);
u8 Actor_TurnTowardPoint(Thing *t, f32 *to, s16 step);

f32 Angle_Sin16(s32 angle);
f32 Angle_Cos16(s32 angle);

/* Answers whether one on/off switch (number bit, 0-31) of a 32-switch word is on. AlphaHunter_WaitForEventFlag uses
   it to test a story flag every frame it waits.
   Code note: a tiny helper the compiler copies into its caller; going through it keeps the original's order of the
   two values in the test, so the code rebuilds exactly.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 IsBitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 1, step 1. Walks along its route (the room's route group the hunter's record names) at its walking speed
   (from the game's table of enemy speeds, gEnemySpeeds) until its timer ends, then chooses to idle or roam again.
   When it notices someone within 250 game units it waits out a reaction time (a random number of frames from the
   hunter's row of the game's wait table, Enemy_RollWaitFrames), and goes for them if they are still there.
   Runs every frame it is in action 1 (AlphaHunter_RunMoveAction), step 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_Roam(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(t, 1);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
        break;
    case 1:
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        } else {
            Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
            Actor_TurnTowardPoint(t, t->goalPos,
                    t->turnSpeed);
            if (Enemy_PickTarget(t, 0xFA) != 0) {
                t->act[2]++; /* on to the next piece */
                *(s16 *)t->unkC = Enemy_RollWaitFrames(t->waitRow);
            }
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        break;
    case 2:
        frames = *(s16 *)t->unkC - 1;
        *(s16 *)t->unkC = frames;
        if ((s16)frames <= 0) {
            if (Enemy_PickTarget(t, 0xFA) != 0) {
                AlphaHunter_StartChase(t);
            } else {
                t->act[2] = 1;
            }
        }
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 3. Closes in on its target, with motion 1 (walking) from more than 200 game units away and motion 2
   nearer; it does not change between them in the first half second. Each frame, once its short wait is over, it tries
   to start an attack (AlphaHunter_TryStartAttack); it drips blood as it goes. Goes to step 0 when it loses the target
   and to step 4 (the approach) when its timer runs out.
   Runs every frame it is in action 1 (AlphaHunter_RunMoveAction), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ChaseTarget(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_UpdateChaseGoal(t, 0);
        /* A half-second lock on changing motion (unk10), and a marker of which motion it is in: 1 near (motion 2), 0
           far (motion 1), kept in the hunter's record at 0x98 (pad098). */
        *(s16 *)t->unk10 = 30 / gFrameStep;
        if (t->targetDist <= 200.0f) {
            AlphaHunter_ChangeMotion(t, 2);
            *(s16 *)t->pad098 = 1;
        } else {
            AlphaHunter_ChangeMotion(t, 1);
            *(s16 *)t->pad098 = 0;
        }
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        AlphaHunter_ClearAim(t);
        break;
    case 1:
        /* A short wait first (unkC, frames); after it, try an attack each frame. */
        if (*(s16 *)t->unkC != 0) {
            frames = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = frames;
            if ((s16)frames <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t) != 0) {
            AlphaHunter_ClearAim(t);
            break;
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Enemy_UpdateChaseGoal(t, 1);
        AlphaHunter_TurnTowardPoint(t, t->goalPos, 0x200);
        AlphaHunter_AimBodyAtTarget(t, 1);
        Enemy_DripBlood(t, &t->pickup);
        if (*(s16 *)t->unk10 == 0) {
            if (*(s16 *)t->pad098 != 0) {
                if (!(t->targetDist <= 200.0f)) {
                    AlphaHunter_ChangeMotion(t, 1);
                    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                    *(s16 *)t->pad098 = 0;
                }
            } else if (t->targetDist <= 200.0f) {
                AlphaHunter_ChangeMotion(t, 2);
                Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
                *(s16 *)t->pad098 = 1;
            }
        } else {
            frames = *(s16 *)t->unk10 - 1;
            *(s16 *)t->unk10 = frames;
            if ((s16)frames <= 0) {
                *(s16 *)t->unk10 = 0;
            }
        }
        if (!(Enemy_PickTarget(t, 0xFA) & 0xFF)) {
            AlphaHunter_ChangeAction(t, 1, 0); /* to AlphaHunter_Idle */
            break;
        }
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            AlphaHunter_ChangeAction(t, 1, 4); /* to AlphaHunter_ApproachTarget */
        }
        break;
    }
}

/* Action 1, step 6. A hop: plays the take-off (motion 4), leaves the ground on its frame 18 moving 20 game units a
   frame along its heading and 32 up, falls (3.2 game units a frame are taken off the rising speed each frame, the
   word D_00239E3C) until it lands, plays the landing (motion 5) and chooses what to do next. Nothing can hit it from
   take-off until it lands.
   Runs every frame it is in action 1 (AlphaHunter_RunMoveAction), step 6.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_HopForward(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotion(t, 4);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 1:
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++; /* on to the next piece */
            t->unkCC = 20.0f * Angle_Sin16(t->rot[1]);
            t->unkD0 = 32.0f;
            t->unkD4 = 20.0f * Angle_Cos16(t->rot[1]);
            t->noFloor = 1; /* it is not put on the floor */
        }
        break;
    case 2:
        /* In the air: its body turn (a quaternion, four numbers for a turn) comes from the hunters' shared pose,
           with nothing left over to blend. */
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = floorY;
            t->noFloor = 0;
            AlphaHunter_ChangeMotion(t, 5);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 2, step 1: one of the attacks the alpha hunter picks at 150 game units, at a target holding something (1 time
   in 4).

   Pieces:
     0  note the heading to the target (kept in unk10 for now). A target more than about 112 degrees to the side gets
        a half-turn first (animation 0x1C, the half-turn, piece 1); else straight to piece 2 (animation 0, standing).
        Its "left out of hits and collision" switch goes off, so it takes part in them again (value 1 of its
        contactFlags byte; the code writes that byte under an older name, parts[33])
     1  when the half-turn ends, face the other way
     2  turn toward the target, up to 0x800 (about 11 degrees) a frame; when it faces it, swing (animation 0x13, the
        mid-range swing)
     3  when the swing ends, switch "left out of hits and collision" back on and choose the next action

   Where it sits: action 2 (AlphaHunter_RunAttackAction), step 1.
   Runs every frame of that attack; you see the hunter turn to you and swing.

   How the games differ: File 2's copy swings at once and turns during the swing.

   Name: worked out from what it does (one of the 150-unit picks).
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_MidRangeAttack(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
        if (t->targetAngle >= 0x5000 || t->targetAngle < -0x4FFF) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x1C);
        } else {
            t->act[2] += 2;
            AlphaHunter_ChangeMotion(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] = t->rot[1] - 0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
        }
        break;
    case 2:
        if (Enemy_TurnBy(&t->actor, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x13);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 2, step 3: the attack the alpha hunter picks at 150 game units at a target with nothing in its hands.

   Pieces:
     0  note the heading to the target; a target more than about 112 degrees to the side gets a half-turn first
        (animation 0x1C, piece 1), else straight to piece 2. It takes part in hits and collision again (its
        contactFlags byte, written as parts[33], loses its value 1)
     1  when the half-turn ends, face the other way
     2  turn toward the target, up to 0x800 (about 11 degrees) a frame; when it faces it, swing (animation 0x15)
     3  when the swing ends, leave hits and collision out again. That swing leaves it turned further round, so it is
        turned on by 0x5000 (about 112 degrees; 0x10000 is a full turn) to match; then it chooses its next action

   Where it sits: action 2 (AlphaHunter_RunAttackAction), step 3.
   Runs every frame of that attack; you see the hunter swing and end turned further round.

   How the games differ: File 2's copy swings at once and turns during the swing.

   Name: worked out from what it does (the pick for a target with nothing in its hands).
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_AttackUnarmedTarget(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
        if (t->targetAngle >= 0x5000 || t->targetAngle < -0x4FFF) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x1C);
        } else {
            t->act[2] += 2;
            AlphaHunter_ChangeMotion(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] = t->rot[1] - 0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
        }
        break;
    case 2:
        if (Enemy_TurnBy(&t->actor, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x15);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
            t->rot[1] = t->rot[1] + 0x5000;
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 2, step 5: the alpha hunter's usual close attack (a target within 100 game units with more than a quarter of
   its health; also 2 times in 4 at 150 game units at a target holding something).

   Pieces:
     0  note the heading to the target; a target more than about 112 degrees to the side gets a half-turn first
        (animation 0x1C, piece 1), else straight to piece 2. It takes part in hits and collision again (its
        contactFlags byte, written as parts[33], loses its value 1)
     1  when the half-turn ends, face the other way
     2  turn toward the target, up to 0x800 (about 11 degrees) a frame; when it faces it, swing (animation 0x1F, the
        close swing)
     3  when the swing ends, leave hits and collision out again and stand and aim (action 1 step 2,
        AlphaHunter_StandAndAim)

   Where it sits: action 2 (AlphaHunter_RunAttackAction), step 5.
   Runs every frame of that attack; you see the hunter swing at you up close.

   How the games differ: File 2's copy swings at once and turns during the swing.

   Name: worked out from what it does (the usual pick within 100 game units).
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_CloseAttack(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
        if (t->targetAngle >= 0x5000 || t->targetAngle < -0x4FFF) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x1C);
        } else {
            t->act[2] += 2;
            AlphaHunter_ChangeMotion(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] = t->rot[1] - 0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
        }
        break;
    case 2:
        if (Enemy_TurnBy(&t->actor, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++; /* on to the next piece */
            AlphaHunter_ChangeMotion(t, 0x1F);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChangeAction(t, 1, 2); /* to AlphaHunter_StandAndAim */
        }
        break;
    }
}

/* Action 3, step 2. Falls from a hit: plays motion 0xC, or 0xD when the hit landed in the special place (hitWhere not
   0), then goes on to the down action (action 4). While it lives it gets up (step 3 after 0xD, else step 1). When it
   has no health left: if its enemy set's respawn value is 1 ("fade out and come back later at one of the room's
   respawn points") it fades out to come back elsewhere (step 4); otherwise it lies dead (step 2 after 0xD, else
   step 0). Despite its name it always ends in the down action; "recover" is the getting up that follows.
   Runs every frame it is in action 3 (AlphaHunter_RunHurtAction), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RecoverFromHit(Thing *t) {
    u8 direction;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        direction = t->hitWhere;
        *(s16 *)t->unk10 = direction;
        AlphaHunter_ChangeMotion(t,
            (s16)direction != 0 ? 0xDU : 0xCU);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                if (*(s16 *)t->unk10 != 0) {
                    if (gEnemySets[t->set].respawn == 1) {
                        AlphaHunter_ChangeAction(t, 4, 4); /* to AlphaHunter_FadeOutAndRelocate */
                    } else {
                        AlphaHunter_ChangeAction(t, 4, 2); /* to AlphaHunter_LieDownPosture1 */
                    }
                } else if (gEnemySets[t->set].respawn == 1) {
                    AlphaHunter_ChangeAction(t, 4, 4); /* to AlphaHunter_FadeOutAndRelocate */
                } else {
                    AlphaHunter_ChangeAction(t, 4, 0); /* to AlphaHunter_LieDownPosture2 */
                }
            } else if (*(s16 *)t->unk10 != 0) {
                AlphaHunter_ChangeAction(t, 4, 3); /* to AlphaHunter_GetUpPosture1 */
            } else {
                AlphaHunter_ChangeAction(t, 4, 1); /* to AlphaHunter_GetUpPosture2 */
            }
        }
        break;
    }
}


/* Step 3 of the hurt action: turns to face whoever hit it (its attacker, which AlphaHunter_TakeHit keeps in the
   hunter's partner slot), or away from them when the hit landed in the special place (hitWhere), and hops away from
   them at 5 game units a frame, backward or forward, rising at 12 game units a frame at first (motion 0x1A or 0x1B).
   Each frame 3.2 game units a frame are taken off the rising speed (the word D_00239E3C), so it comes down. It lands
   on the floor with motion 5 and then picks a target and its next action, or idles.
   Runs every frame it is in action 3 (AlphaHunter_RunHurtAction), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_HopFromHit(Thing *t) {
    Thing *target = t->partner;
    s16 yaw;
    s32 motion;
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        /* Its body turn (a quaternion, four numbers for a turn) comes from the hunters' shared pose, with nothing
           left over to blend; then set the hop's speed, and mark it in the air (unk10 0). */
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        t->act[2]++; /* on to the next piece */
        yaw = Enemy_BearingFromTarget(t, target);
        if (t->hitWhere != 0) {
            t->rot[1] = yaw ^ 0x8000;
            t->unkD4 = 5.0f;
            motion = 0x1B;
        } else {
            t->rot[1] = yaw;
            t->unkD4 = -5.0f;
            motion = 0x1A;
        }
        t->unkD0 = 0.0f;
        t->unkCC = 0.0f;
        flvecRotY(&t->unkCC, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->unkD0 = 12.0f;
        *(s16 *)t->unk10 = 0;
        AlphaHunter_ChangeMotion(t, motion);
        break;
    case 1:
        /* In the air: the same shared body turn, move, fall; on reaching the floor, land (unk10 1) with motion 5. */
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            t->pos[1] = floorY;
            *(s16 *)t->unk10 = 1;
            AlphaHunter_ChangeMotion(t, 5);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (Enemy_PickTarget(t, 0xFA) != 0) {
                AlphaHunter_ChooseNextAction(t);
            } else {
                AlphaHunter_StartIdleOrRoam(t);
            }
        }
        break;
    }
}

/* Step 7 of the hurt action: a hop away from whoever hit it, as in AlphaHunter_HopFromHit (turned to face or away
   from the attacker, 5 game units a frame and rising at 12 at first, motion 0x1A or 0x1B, landing with motion 5).
   All the while players' aim skips it (enemyFlags 1). When the landing ends it is knocked down (hurt step 5,
   AlphaHunter_KnockedDown).
   Runs every frame it is in action 3 (AlphaHunter_RunHurtAction), step 7.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_HopFromHitThenKnockDown(Thing *t) {
    Thing *target = t->partner;
    s16 yaw;
    s32 motion;
    f32 floorY;
    u8 kind;

    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        t->act[2]++; /* on to the next piece */
        yaw = Enemy_BearingFromTarget(t, target);
        if (t->hitWhere != 0) {
            t->rot[1] = yaw ^ 0x8000;
            t->unkD4 = 5.0f;
            motion = 0x1B;
        } else {
            t->rot[1] = yaw;
            t->unkD4 = -5.0f;
            motion = 0x1A;
        }
        t->unkD0 = 0.0f;
        t->unkCC = 0.0f;
        flvecRotY(&t->unkCC, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->unkD0 = 12.0f;
        *(s16 *)t->unk10 = 0;
        AlphaHunter_ChangeMotion(t, motion);
        break;
    case 1:
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            t->pos[1] = floorY;
            *(s16 *)t->unk10 = 1;
            AlphaHunter_ChangeMotion(t, 5);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            AlphaHunter_ChangeAction(t, 3, 5); /* to AlphaHunter_KnockedDown */
        }
        break;
    }
}

/* Action 4, step 4. Dead: lies still for 20 frames (two thirds of a second), fades out (its colour drops by 8 of 255
   a frame, about a second) and is hidden. Once its enemy set's wait timer is off (it reads 0xFF) and the room has a
   respawn point for it, it goes there with full health and starts action 10 (reset), at the step the respawn point's
   record gives.
   Runs every frame it is in action 4 (AlphaHunter_RunDownAction), step 4.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_FadeOutAndRelocate(Thing *t) {
    RelocRecord *record;
    u8 level;
    s32 frames;

    t->moveFlags = 4;
    t->enemyFlags |= 0x209;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
        if (t->posture == 1) {
            AlphaHunter_ChangeMotion(t, 0xE);
        } else {
            AlphaHunter_ChangeMotion(t, 0xF);
        }
        break;
    case 1:
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        level = t->color[0];
        t->color[3] = t->color[1] = t->color[2] = level;
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3:
        t->moveFlags |= 1; /* for this frame: walls do not stop it */
        t->visible = 0; /* not drawn */
        if (gEnemySetTimer[t->set] == 0xFF) {
            record = Epp_LookUpRespawnPoint(t->room,
                gWorldState.roomVariant[t->room], t->params[9]);
            if (record != NULL) {
                gEnemySets[t->set].dead = 0;
                gEnemySets[t->set].unk43[0] = record->unk1;
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                t->hp = t->maxHp;
                t->noFloor = 1; /* it is not put on the floor */
                AlphaHunter_ChangeAction(t, 0xA, record->unk0);
            }
        }
        break;
    }
}

/* Action 5 (hidden), step 3. Standing in plain view (motion 0), it waits until its enemy set is let go, then until a
   story flag is on, then as many seconds as the set says, and chooses to idle or roam. The story flag is one of bank 6
   of the game's on/off story flags (event flags), numbered by the hunter's sixth parameter (0: none, no wait). All the
   while walls do not stop it and nothing can hit it (move switches 1 and 4), and players' aim and partners skip it
   (enemyFlags 1 and 0x200; its 8 is not known yet).
   Runs every frame it is in action 5 (AlphaHunter_RunHiddenAction), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_WaitForEventFlag(Thing *t) {
    u8 bit;
    s32 sbit;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        AlphaHunter_ChangeMotionNoBlend(t, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            sbit = t->params[5];
            if (sbit == 0 || IsBitSet(gWorldState.flagBanks[6][(u8)sbit >> 5], (u8)sbit & 0x1F)) {
                t->act[2] = 3;
            } else {
                t->act[2]++; /* on to the next piece */
            }
            t->unkC2B = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        bit = t->params[5];
        if (IsBitSet(gWorldState.flagBanks[6][bit >> 5], bit & 0x1F)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}
