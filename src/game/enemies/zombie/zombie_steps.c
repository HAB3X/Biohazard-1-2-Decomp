/* BOTH GAMES | game > enemies > zombie > zombie_steps.c */
/* Zombie (type 1), both games: the small steps of its actions that both games build the same way: waiting poses
   (Zombie_PauseStart, Zombie_HoldPoseStart, Zombie_LieStillStart), the walks to a point and home, the drop to the
   floor (Zombie_DropStart, Zombie_FallToFloor), the four ways of getting up (Zombie_GetUpPoseA to D), the waits for
   its enemy set (Zombie_WaitForSetThenGetUp and the others), the door entrances and the hit and down tests.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "script.h"
#include "options.h"
#include "job.h"
#include "savedtarget.h"
#include "gamma_hunter_f1.h"
#include "actor_step.h"
#include "game_enemies_common_update_decls.h"
#include "game_enemies_zombie_decls.h"
#include "game_enemies_zombie_types.h"
#include "enemy_splash.h"
#include "regis_licker.h"
#include "room_model_turn.h"
#include "game_enemies_zombie_file_types.h"
#include "game_enemies_licker_decls.h"
#include "enums/act_zombie.h"



extern Rec8 D_006E5380[];

void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
u8 Enemy_PickIdleMotion(void);
s8 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void Enemy_EndAction(Thing *t);


/* The actor's walk to a destination: its position, the next point on the way and the destination. */
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[VER(0xC44, 0xC60) - 0x44];
    Vec3 next;
    u8 pad2[VER(0xC9B, 0xCB7) - VER(0xC50, 0xC6C)];
    s8 node;
    u8 pad3[VER(0xD6C, 0xD84) - VER(0xC9C, 0xCB8)];
    Vec3 goal;
} StepsDestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);


extern StepsActorSpeed gEnemySpeeds[];

void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
void Zombie_StartWander(Thing *t);
void Enemy_SaveOldActionAndEnd(Thing *t);
s16 Enemy_RollWaitFrames(u8 row);
void Enemy_EnterAction(
    Thing *t, s32 act, s32 step);

typedef struct {
    u8 pad0[0xA];
    u8 step;
} StepsStepView;

typedef struct {
    u8 pad0[0xC];
    s16 timer;
} StepsTimerView;
void Sound_StartFromBank(Thing *t, u8 sound, s32 a);

extern u8 gEnemySetTimer[];
s32 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_StartAction1ByOnline(Thing *t);

f32 Coll_GetFloorHeight(f32 *p, u8 *kind, s32 want);

s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 chance);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);

void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);




/* Action 1, step 6, piece 0: starts an idle motion (picking a new one unless its last step was 6 too) and a
   one-second wait (0x3C / gFrameStep: 60ths of a second). It also clears its fast-walk mark (unkC37, which the slope
   steps read to pick their faster motion).
   Runs on the first frame a zombie pauses (action 1, Zombie_Move, step 6, Zombie_Pause, piece 0); you see it stop
   and stand.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_PauseStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    if (t->prevAct[1] != 6) {
        t->pickup = Enemy_PickIdleMotion();
    }
    Zombie_SetMotionBlend(t, t->pickup, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0;
    t->timer0 = 0x3C / gFrameStep;
}

/* Action 1, step 9, piece 1: turns toward its target and grabs at it (action 2, step 5, Zombie_ReachGrab) when it
   has a target (enemy flag 0x800) closer than 150 game units that is not being shoved or knocked over (motion
   kind 0x90).
   Runs every frame a zombie reaches for its target (action 1, Zombie_Move, step 9, Zombie_ReachForTarget, piece 1);
   you see it turn toward you with its arms out, then lunge.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReachForTargetLoop(Thing *t) {
    Thing *target = t->target;

    if (t->targetDist < 150.0f && (t->enemyFlags & 0x800) && target != NULL && target->motionKind
 != 0x90) {
        Enemy_EnterAction(t, 2, 5); /* to Zombie_ReachGrab */
    } else {
        t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
    }
    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 11, piece 0: goes on to the next piece, sets its wait to its enemy set's seconds and plays
   the motion its action argument names, and clears its fast-walk mark (unkC37).
   Runs on the first frame of action 1 (Zombie_Move), step 11 (Zombie_HoldPose), piece 0; you see the zombie strike
   its pose.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldPoseStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->timer1 = (s16)gEnemySets[t->set].startDelay * 0x3C / gFrameStep;
    Zombie_SetMotionBlend(t, t->act[3], 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0;
}

/* Action 1, step 11, piece 1: steps its motion and counts its wait down; when the wait ends it picks a new action
   (Enemy_SaveOldActionAndEnd chooses by its kind). It goes on to piece 2, with a short random wait, when it has a
   target (enemy flag 0x800) within 300 game units.
   Runs every frame it is in action 1 (Zombie_Move), step 11 (Zombie_HoldPose), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldPoseLoop(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_SaveOldActionAndEnd(t);
        return;
    }
    if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 300.0f) {
        t->act[2]++; /* on to the next piece */
        t->timer0 = Enemy_RollWaitFrames(t->waitRow);
    }
}

/* Action 1, step 12, piece 0: goes on to the next piece, records its pose as 6 (lying still; the get-up steps set 0,
   standing), sets a wait of one second (30 frames at 30 a second) for each unit of its parameter and starts its
   lying motion at a random frame from 0 to 69.
   Runs on the first frame of action 1 (Zombie_Move), step 12 (Zombie_LieStill), piece 0; you see a zombie lying on
   the floor.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieStillStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->posture = 6;
    t->timer1 = t->params[5] * 0x1E;
    Zombie_SetMotionFromFrame(t, VER(0x61, 0x2F), 0, (f32)(random_number(1) % 70));
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 14, piece 0: checks whether the way to its goal is blocked, picks its next point and starts
   walking. The test line runs 20 game units above its feet and the goal, so the floor itself is not in the way.
   It also sets its fast-walk mark (unkC37 = 1).
   Runs on the first frame a zombie sets off for a point (action 1, Zombie_Move, step 14, Zombie_GoToPoint, piece 0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoToPointStart(Thing *t) {
    StepsDestView *v = (StepsDestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++; /* on to the next piece */
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    Zombie_SetMotionBlend(t, VER(8, 3), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 1;
}

/* Action 1, step 20, piece 0: takes its home point as its goal (from the table of eight home circles,
   D_006E5380, row unkBA7) and starts walking.
   Runs on the first frame a zombie heads home (action 1, Zombie_Move, step 20, Zombie_ReturnHome, piece 0); you see
   it turn and walk back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ReturnHomeStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    FIELD(t, f32, VER(0xD6C, 0xD84)) = D_006E5380[t->unkBA7].v;
    FIELD(t, f32, VER(0xD70, 0xD88)) = D_006E5382[t->unkBA7].v;
    FIELD(t, f32, VER(0xD74, 0xD8C)) = D_006E5384[t->unkBA7].v;
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 23, piece 1: heads for the current point of its route (from its route group, unkB9D), turning
   toward it.
   Runs every frame a zombie walks its route (action 1, Zombie_Move, step 23, Zombie_FollowRoute, piece 1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FollowRouteLoop(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->turnSpeed);
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 24, piece 0: shows the zombie where its enemy set places it and starts its idle motion.
   Runs on the first frame of action 1 (Zombie_Move), step 24 (Zombie_StandAtPlacement), piece 0; you see the zombie
   appear standing at its spot.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StandAtPlacementStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->visible = 1; /* drawn */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->pos[0] = gEnemySets[t->set].pos[0];
    t->pos[1] = gEnemySets[t->set].pos[1];
    t->pos[2] = gEnemySets[t->set].pos[2];
}

/* Action 1, step 24, piece 1: steps its motion and counts its wait down; at zero it goes on to its attack
   (action 2, step 7, Zombie_HopToSetPlace) when it has a target (enemy flag 0x800) within 230 game units.
   Runs every frame of action 1 (Zombie_Move), step 24 (Zombie_StandAtPlacement), piece 1; you see it stand until you
   come close.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StandAtPlacementWait(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        t->timer1 = 0;
        if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 230.0f) {
            Enemy_EnterAction(t, 2, 7);
        }
    }
}

/* Action 1, step 25, piece 0: goes on to the next piece and starts its lying motion.
   Runs on the first frame of action 1 (Zombie_Move), step 25 (Zombie_LieWait), piece 0; you see the zombie lie down.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieWaitStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 25, piece 1: steps its motion. Each time the motion loops it counts its wait down, and at zero it
   ends the action and picks a new one. On a frame the motion does not loop and it has a target (enemy flag 0x800),
   it goes on to piece 2 with a short random wait.
   Runs every frame it is in action 1 (Zombie_Move), step 25 (Zombie_LieWait), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieWaitLoop(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++; /* on to the next piece */
        t->timer0 = Enemy_RollWaitFrames(t->waitRow);
    }
}

/* Action 1, step 25, piece 2: counts its wait down; when it ends, a zombie that still has a target (enemy flag
   0x800) starts wandering (Zombie_StartWander), and one without goes back to piece 1.
   Runs every frame it is in action 1 (Zombie_Move), step 25 (Zombie_LieWait), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieWaitRecheck(Thing *t) {
    if (--t->timer0 <= 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 26, piece 0: goes on to the next piece, starts walking and heads for the current point of
   its route (from its route group, unkB9D).
   Runs every frame it is in action 1 (Zombie_Move), step 26 (Zombie_SlowRouteWalk), piece 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SlowRouteWalkStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, VER(0xA, 6), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    Enemy_UpdateRouteGoal(t, 0, (s8)t->unkB9D);
}

/* Action 1, step 26, piece 2: steps its motion while turning slowly toward its route goal (0x40 a frame, with
   0x10000 a full turn: about a thousandth of a turn). When its wait ends, a zombie with a target (enemy flag 0x800)
   starts wandering; one without goes back to piece 1 (Zombie_WalkRouteGoalUntilWait).
   Runs every frame it is in action 1 (Zombie_Move), step 26 (Zombie_SlowRouteWalk), piece 2
   (gZombieSlowRouteWalkPieces row 2); you see it shuffle slowly along its route.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SlowRouteWalkLoop(Thing *t) {
    StepsTimerView *v = (StepsTimerView *)t;

    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
    Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
    if (--v->timer <= 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
            return;
        }
        t->act[2] = 1;
    }
}

/* Action 1, step 29, piece 0: makes the route node its target stands in its goal and starts its motion, or ends the
   action when it has no target. It also copies its wait (timer0) into its turn step. The 8 is the map layer the
   node lookup (flGetHierarchySI) searches.
   Runs every frame it is in action 1 (Zombie_Move), step 29 (Zombie_GoToTargetNode), piece 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoToTargetNodeStart(Thing *t) {
    Thing *target = t->target;

    t->act[2]++; /* on to the next piece */
    if (target == NULL) {
        Enemy_EndAction(t);
        return;
    }
    t->turnStep = t->timer0;
    Nav_GetNodePos(&FIELD(t, u8, VER(0xC44, 0xC60)), flGetHierarchySI(target->pos, 8));
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 29: when its motion ends, ends the action so it picks what to do next.
   Runs every frame it is in action 1 (Zombie_Move), step 29 (Zombie_GoToTargetNode), piece 4; you see it finish
   walking to the place you stood.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoToTargetNodeFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        Enemy_EndAction(t);
    }
}

/* Starts its idle motion and clears its fast-walk mark (unkC37), then starts the half-turn grab (action 2 step 6,
   Zombie_HalfTurnGrab) once it has a target (enemy flag 0x800).
   Runs every frame it is in action 1 (Zombie_Move), step 33.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_IdleThenHalfTurnGrab(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (t->enemyFlags & 0x800) {
            Enemy_EnterAction(t, 2, 6); /* to Zombie_HalfTurnGrab */
        }
        break;
    }
}

/* Action 1, step 36, piece 1: steps its motion and counts its wait down. At zero it ends the action: with a target
   (enemy flag 0x800) it picks its next action at once (Enemy_EndAction); without one it keeps a note of this action
   first (Enemy_SaveOldActionAndEnd).
   Runs every frame a zombie lies for a while (action 1, Zombie_Move, step 36, Zombie_LieForAWhile, piece 1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieForAWhileCountdown(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        if (t->enemyFlags & 0x800) {
            Enemy_EndAction(t);
        } else {
            Enemy_SaveOldActionAndEnd(t);
        }
    }
}

/* Action 2 (grab): waits while it holds its target. When the target answers 4 (it got away, GRAB_ESCAPED in
   grabbed.h) or 7 (not named yet) the zombie loses 10 health (but never its last) and plays one of two let-go
   motions, one for each answer. When its wait runs out (counted at each loop of its motion) it sends the target 0x63
   (99, GRAB_KILL: the hold is over; a character with health left then breaks free).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2 (Zombie_GrabC), piece 3 in File 1, and action 2
   (Zombie_RunGrab), step 2 (Zombie_ThirdGrab), piece 3 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitWhileHolding(Thing *t) {
    Thing *partner = t->target;
    u8 link = t->grabAnswer;

    if (link == 7) {
        t->act[2] = 5;
        t->hp -= 0xA;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        Zombie_SetMotionBlend(t, VER(0x4B, 0x27), 0);
        return;
    }
    if (link == 4) {
        t->act[2] = 5;
        t->hp -= 0xA;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        Zombie_SetMotionBlend(t, VER(0x4A, 0x26), 0);
        return;
    }
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        if (--t->timer1 < 0) {
            t->act[2] = 5;
            partner->grabAnswer = 0x63;
            Zombie_SetMotionBlend(t, VER(0x4B, 0x27), 0);
        }
    }
}

/* Action 2, step 3, piece 0: goes on to the next piece, starts its turning motion and notes the heading toward its
   target (its own facing plus the target's angle) for the next piece. It clears mark 1 of parts[33] (other enemies
   clear this mark when their attack starts to hurt) and enemy flag 0x20 (it has turned on someone who hit it).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 3 (Zombie_TurnGrab), piece 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_TurnGrabStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->parts[33] &= 0xFE;
    Zombie_SetMotionBlend(t, VER(0x3C, 0x19), 0);
    t->timer2 = t->targetAngle + t->rot[1];
    t->enemyFlags &= ~0x20;
}

/* Action 2, step 3: turns toward the heading it noted, 0x800 a frame (an eighth of a turn, with 0x10000 a full
   turn), and, when it is there, goes on to the next piece.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 3 (Zombie_TurnGrab), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_TurnGrabTurn(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    if (Enemy_TurnYawLimited(&t->actor, t->timer2 - t->rot[1], 0x800) != 0) {
        t->act[2]++; /* on to the next piece */
    }
}

/* Action 2, step 3: steps its motion at a speed that depends on the zombie and, when it ends, puts it in action 1
   step 31 (Enemy_StartAction1ByOnline; File 1 picks step 6 online).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 3 (Zombie_TurnGrab), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_TurnGrabEnd(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
        Enemy_StartAction1ByOnline(t);
    }
}

/* Action 2, step 6, piece 0: starts one of two turning motions, by whether its target is behind it (more than
   0x5000 either way, with 0x10000 a full turn: about 110 degrees). It clears the grab answer, mark 1 of parts[33]
   and enemy flag 0x20, and sets its fast-walk mark (unkC37).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 6 (Zombie_HalfTurnGrab), piece 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HalfTurnGrabStart(Thing *t) {
    s16 yaw;

    t->timer2 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, VER(0x71, 0x40), 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, VER(0x3D, 0x1C), 0);
    }
    t->grabAnswer = 0;
    t->parts[33] &= 0xFE;
    t->unkC37 = 1;
    t->enemyFlags &= ~0x20;
}

/* Action 2, step 7, piece 0: starts its hop to the place of its enemy set: arms a six-second timer (0x168 /
   gFrameStep), raises its event flag if it is not raised yet, and sets its sideways speeds (unkCC and unkD4, x and z)
   so it covers the way in 16 frames. The place is 30 game units in front of its set's point (D_006E5548), turned to
   its heading.
   Runs on the first frame of action 2 (Zombie_RunGrab), step 7, piece 0, in both games (File 1's step is
   Zombie_HopToSetPlace; File 2's has no name yet); you see it jump toward you.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HopToSetPlaceStart(Thing *t) {
    Vec3 offset;
    s32 id;
    s32 bit;
    u32 word;
    f32 dx;
    f32 dz;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->act[2]++; /* on to the next piece */
    t->timer2 = 0x168 / gFrameStep;
    id = t->params[3];
    bit = 1 << (id & 0x1F);
    word = gWorldState.flagBanks[6][id >> 5];
    if (!(word & bit)) {
        EvFlag_PutAsOurs(id, 1);
    }
    offset = D_006E5548;
    flvecRotY(&offset.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    dx = offset.x + gEnemySets[t->set].pos[0];
    dz = offset.z + gEnemySets[t->set].pos[2];
    dx -= t->pos[0];
    dz -= t->pos[2];
    t->unkCC = dx / 16.0f;
    t->unkD4 = dz / 16.0f;
    Zombie_SetMotionBlend(t, VER(0x6A, 0x39), 0);
}

/* Action 2, step 10, piece 0: starts a fall: goes on to the next piece with a downward speed (unkD0) of 12 game
   units a frame, plays its motion from frame 50, clears mark 1 of parts[33] and starts sound 0x53 from its sound
   bank as the fall begins.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 10 (Zombie_Drop), piece 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_DropStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->unkD0 = -12.0f;
    Zombie_SetMotionFromFrame(t, VER(0x24, 0x35), 0, 50.0f);
    t->parts[33] &= 0xFE;
    Sound_StartFromBank(t, 0x53, 1);
}

/* Action 2, step 10, piece 1: falls with its motion held, 4.5 game units a frame faster each frame, up to 300 game
   units a frame; when it reaches the floor it goes on to the next piece and sets mark 1 of parts[33].
   Runs every frame it is in action 2 (Zombie_RunGrab), step 10 (Zombie_Drop), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FallToFloor(Thing *t) {
    u8 kind;
    f32 floor;
    f32 y;
    f32 vy;

    Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
    floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    vy = t->unkD0;
    y = t->pos[1] + vy;
    t->pos[1] = y;
    if (y <= floor) {
        t->act[2]++; /* on to the next piece */
        t->pos[1] = floor;
        t->parts[33] |= 1;
    }
    vy = t->unkD0 - 4.5f;
    t->unkD0 = vy;
    if (vy <= -300.0f) {
        t->unkD0 = -300.0f;
    }
}

/* Action 2, step 10, piece 2: lets the game keep it on the floor again (noFloor 0; the waiting step before the drop
   turned this off) and steps its motion; when it ends it gets up (action 4 step 3, Zombie_GetUpNoBlend).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 10 (Zombie_Drop), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LandThenGetUp(Thing *t) {
    t->noFloor = 0;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        Enemy_EnterAction(t, 4, 3); /* to Zombie_GetUpNoBlend */
    }
}

/* The zombie's hit reaction: marks its enemy set "reacting" (mark 0x10 of the set's dead byte, held while its timer
   runs) and runs the function of its current step.
   Runs every frame it is in action 3, in both games; you see it react to being hit.
   File 1: Steps (gZombieHurtSteps): 0 Zombie_Flinch, 1 Zombie_PlayFallBySide, 2 Zombie_RecoverFromHit, 3
   Zombie_ReactByHitSide, 4 Zombie_StandUp, 5 Zombie_PlayHitMotion, 6 Zombie_StartDownMotion, 7 Zombie_LieForTenUpdates,
   8 Zombie_StartDownMotionLate. File 2: Steps (gZombieHurtSteps): 0 Zombie_Flinch, 1 Zombie_PlayFallBySide, 2
   Zombie_FallAction, 3 Zombie_FallActionFromStart, 4 a step with no name yet, 5 Zombie_ThrownOff, 6
   Zombie_PlayMotion3FThenEnd, 7 Zombie_StartDownMotion, 8 Zombie_LieForTenUpdates, 9 Zombie_StartDownMotionLate.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_MarkSetAndRunStep(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    gZombieHurtSteps[t->act[1]](t);
}

/* Action 3 (hit reaction), step 0: the zombie turns on whoever hit it (Enemy_SwitchTargetToAttacker) and plays a
   flinch: the low four bits of its action argument pick which flinch motion, the high four bits how the motion blends
   in. When the argument has 0x10 it first clears its set's "reacting" mark. It picks what to do next when the motion
   ends; you see it jerk back from the hit.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_Flinch(Thing *t) {
    if (t->act[3] & 0x10) {
        gEnemySets[t->set].dead &= 0xEF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        Zombie_SetMotionBlend(t, (t->act[3] & 0xF) + VER(0x13, 7), t->act[3] >> 4);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* Action 3 (hit reaction): the zombie turns on whoever hit it and plays a fall motion: one for hit side 0, another
   for any other side (which side 0 is, the code does not show). Then it picks what to do next.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_PlayFallBySide(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        if (t->hitWhere == 0) {
            Zombie_SetMotionBlend(t, VER(0x21, 0xB), 0);
            break;
        }
        Zombie_SetMotionBlend(t, VER(0x22, 0xC), 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* Action 3: while it falls, nothing can hit it (moveFlags 0x24: no hits, and it is carried along by carryMove),
   players' and partners' aim skip it, and its set's mark 8 is cleared. It sets mark 1 of parts[33], plays its first
   falling motion, then goes down (action 4 step 8, Zombie_Reappear). You see it collapse.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 6 in File 1, and action 3
   (Zombie_MarkSetAndRunStep), step 7 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StartDownMotion(Thing *t) {
    t->moveFlags = 0x24;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] |= 1;
        Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EnterAction(t, 4, 8); /* to Zombie_Reappear */
        }
        break;
    }
}

/* Action 3: plays its second falling motion from frame 46 of the motion, then goes down (action 4 step 9,
   Zombie_FadeOutBody). Meanwhile nothing can hit it (moveFlags 4) and aim skips it.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 8 in File 1, and action 3
   (Zombie_MarkSetAndRunStep), step 9 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StartDownMotionLate(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags = 4;
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionFromFrame(t, VER(0x4B, 0x27), 0, 46.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EnterAction(t, 4, 9); /* to Zombie_FadeOutBody */
        }
        break;
    }
}

/* Action 4, step 1: gets up from its first lying pose (nothing can hit it meanwhile, moveFlags 4): plays the motion,
   turns its set's reaction timer off (0xFF) and goes back to idling when the motion ends. On a slope (unkD45 not 0)
   it eases its pushes back to zero once the motion is past frame 50 (File 1) or 90 (File 2). You see it stand up.
   Runs every frame it is in action 4 (Zombie_Downed), step 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GetUpPoseA(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 2;
        Zombie_SetMotion(t, VER(0x37, 0x15), 0);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].frame <= VER(50.0f, 90.0f))) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Action 4, step 4: gets up from its second lying pose (pose 1 while it rises): plays the motion, turns its set's
   reaction timer off (0xFF) and goes back to idling when the motion ends. You see it stand up.
   Runs every frame it is in action 4 (Zombie_Downed), step 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GetUpPoseB(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotionBlend(t, VER(0x52, 0x2E), 0);
        gEnemySetTimer[t->set] = 0xFF;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* Action 4, step 5: gets up from its third lying pose (nothing can hit it meanwhile, moveFlags 4): plays the motion,
   turns its set's reaction timer off (0xFF) and goes back to idling when the motion ends. You see it stand up.
   Runs every frame it is in action 4 (Zombie_Downed), step 5.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GetUpPoseC(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        Zombie_SetMotionBlend(t, VER(0x38, 0x16), 0);
        gEnemySetTimer[t->set] = 0xFF;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* Action 4, step 6: gets up from the pose its parameter names (nothing can hit it meanwhile, moveFlags 4): plays the
   motion, turns its set's reaction timer off (0xFF) and goes back to idling when the motion ends. You see it stand up.
   Runs every frame it is in action 4 (Zombie_Downed), step 6.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GetUpPoseD(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        Zombie_SetMotionBlend(t, t->params[5] + VER(0x3A, 0x17), 0);
        gEnemySetTimer[t->set] = 0xFF;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* Hides the zombie, starts its waiting motion and jumps back to piece 2, the piece that waits before it comes back.
   Runs every frame it is in action 4 (Zombie_Downed), step 10 (Zombie_Relocate), piece 5; action 4 (Zombie_Downed),
   step 11 (Zombie_RelocateOtherPose), piece 5 in File 1, and action 4 (Zombie_Downed), step 10 (Zombie_RunWaitStepA),
   piece 5; action 4 (Zombie_Downed), step 11 (Zombie_RunWaitStepB), piece 5 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HideAndPlayWaitMotion(Thing *t) {
    t->act[2] = 2;
    t->visible = 0; /* not drawn */
    Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
}

/* Waits in its lying motion until its enemy set may start, tells the other players (Enemy_ClearAndSendEvent sends
   event 0x32), then, after the set's seconds, gets up (action 4, step 12, Zombie_GetUpBlend). While it waits, walls do
   not stop it and nothing can hit it (moveFlags 5), aim skips it, and it sets enemy flag 8 (not known yet). You see a
   body on the floor that rises when its moment comes.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 4 in File 1, and action 5 (Zombie_WaitToAppear),
   step 4 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitForSetThenGetUp(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* Waits in its other lying motion until its enemy set may start, tells the other players, then, after the set's
   seconds, gets up (action 4, step 1, Zombie_GetUpPoseA). Meanwhile it is set up as in Zombie_WaitForSetThenGetUp
   (moveFlags 5, enemy flag 8). The "Down" in the name is the lying wait.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 5 in File 1, and action 5 (Zombie_WaitToAppear),
   step 5 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitForSetThenDown(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 2;
        Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 1); /* to Zombie_GetUpPoseA */
        }
        break;
    }
}

/* Waits in one of two lying motions (its parameter picks) until its enemy set may start, tells the other players,
   then, after the set's seconds, gets up (action 4 step 6, Zombie_GetUpPoseD). Meanwhile it is set up as in
   Zombie_WaitForSetThenGetUp (moveFlags 5, enemy flag 8). The "Down" in the name is the lying wait.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 7 in File 1, and action 5 (Zombie_WaitToAppear),
   step 7 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitForSetThenDownVariant(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->params[5] == 0) {
            t->posture = 3;
            Zombie_SetMotionBlend(t, VER(0x3A, 0x17), 0);
        } else {
            t->posture = 4;
            Zombie_SetMotionBlend(t, VER(0x3B, 0x18), 0);
        }
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 6); /* to Zombie_GetUpPoseD */
        }
        break;
    }
}

/* Waits in its other lying motion until its enemy set may start, then, after the set's seconds, reaches for its target
   (action 1, step 9, Zombie_ReachForTarget) and walks after them. When the set starts it tells the other players its
   hidden step, 12 (message 0x32). Until then it lies (posture 1, as when it lies in wait or reaches from the floor)
   and, as in Zombie_WaitForSetThenGetUp, nothing can hit it (moveFlags 5, enemy flag 8).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 12 in File 1, and action 5 (Zombie_WaitToAppear),
   step 12 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitForSetThenWalk(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            t->hiddenStep = 12;
            Enemy_SendChangedMessage(t, 0x32);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 1, 9); /* to Zombie_ReachForTarget */
        }
        break;
    }
}

/* Starts its lying motion and goes straight to lying in wait (action 1 step 30, Zombie_LieInWait). Its later pieces
   would wait for its enemy set and the set's seconds, then start the reaching grab (action 2 step 5, Zombie_ReachGrab),
   but piece 0 always leaves the step, so nothing here runs them. When the set starts they tell the other players hidden
   step 12 (message 0x32).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 13 in File 1, and action 5 (Zombie_WaitToAppear),
   step 13 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitForSetThenReach(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 1;
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0x1E; /* Zombie_LieInWait */
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            t->hiddenStep = 12;
            Enemy_SendChangedMessage(t, 0x32);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 2, 5); /* to Zombie_ReachGrab */
        }
        break;
    }
}

/* Starts holding a pose (action 1 step 11, Zombie_HoldPose): for this frame walls do not stop it and nothing can hit it
   (moveFlags 5), aim skips it, and it tells the other players (event 0x32). You see it take up its pose.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 22 in File 1, and action 5 (Zombie_WaitToAppear),
   step 22 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_EnterHoldPose(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Enemy_ClearAndSendEvent(t, 0);
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = 0xB;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Shows the zombie and starts its walking motion, then keeps playing it without moving it: it walks on the spot.
   Meanwhile moveFlags 5, aim skips it and it sets enemy flag 8 (not known yet).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 23 in File 1, and action 5 (Zombie_WaitToAppear),
   step 23 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ShowAndWalk(Thing *t) {
    StepsStepView *v = (StepsStepView *)t;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (v->step) {
    case 0:
        v->step++;
        t->visible = 1; /* drawn */
        Zombie_SetMotionBlend(t, VER(8, 3), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        return;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        return;
    }
}

/* Action 5, waiting step of a zombie that drops in: stays hidden until its enemy set may start, tells the other
   players (Enemy_ClearAndSendEvent with 1: it takes its goal from the route node at its feet and sends event 0x1E),
   waits the set's seconds, then shows it dropping (action 2 step 10, Zombie_Drop). Meanwhile walls do not stop it,
   nothing can hit it and it moves by its motion's own distance (moveFlags 0xD), and it sets enemy flag 8. Piece 0
   runs on into piece 1.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 34 in File 1, and action 5 (Zombie_WaitToAppear),
   step 34 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitThenDropIn(Thing *t) {
    s16 delay;

    t->moveFlags = 0xD;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionFromFrame(t, VER(0x24, 0x35), 0, 50.0f);
    case 1:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->visible = 1; /* drawn */
            Enemy_EnterAction(t, 2, 0xA);
        }
        break;
    }
}

/* Action 5, waiting step of a zombie that stands in view: plays its idle motion until its enemy set may start,
   waits the set's seconds, then starts action 1 step 33 (Zombie_IdleThenHalfTurnGrab). Enemy flags 0x209: aim skips
   it (1), partners too (0x200), and flag 8 (not known yet).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 37 in File 1, and action 5 (Zombie_WaitToAppear),
   step 37 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StandThenStart(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 0x3C / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_ClearAndSendEvent(t, 0);
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x21;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Runs the function of its current piece while the zombie goes through a door.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 in File 1, and action 7 (Zombie_UseDoor), steps 0 and 3
   in File 2; you see a zombie walk up to a door, open it and go through.
   Pieces (gZombieGoThroughDoorPieces), File 1: 0 Zombie_GoThroughDoorStart, 1 Zombie_WalkToDoorSpot, 2
   Zombie_ChooseDoorStep, 3 Zombie_LeaveByDoor, 4 Zombie_WaitAtDoor, 5 Zombie_OpenDoorAfterWait, 6
   Zombie_StartSidestepWhenDone, 7 Zombie_HoldDoorAndStepToSpot, 8 Zombie_IdleWhenDone, 9 Zombie_WaitAtDoorByStatus.
   File 2 has 14 pieces (substeps_f2.c), with its own door waits and Zombie_ProbeAhead.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoThroughDoor(Thing *t) {
    gZombieGoThroughDoorPieces[t->act[2]](t);
}

/* Piece 0 of going through a door: goes on to the next piece, keeps its animation from moving it this frame, starts
   its walking motion and clears its fast-walk mark (unkC37).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 0 in File 1, and action 7
   (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 0; action 7 (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor),
   piece 0 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoThroughDoorStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0;
}

/* Action 7: when its motion ends, starts its next motion and sets its sideways speed (40 game units, turned to its
   facing). It clears mark 1 of parts[33]. Meanwhile walls do not stop it and nothing can hit it (moveFlags 5).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 6 in File 1, and action 7
   (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 10; action 7 (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor),
   piece 10 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StartSidestepWhenDone(Thing *t) {
    t->moveFlags = 5;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Zombie_SetMotionBlend(t, VER(0x58, 0x33), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Zombie_SetSideSpeedFromFacing(t);
    }
}

/* Action 7: steps its motion and, when it ends, goes on to the next piece and starts its idle motion. Meanwhile walls
   do not stop it and nothing can hit it (moveFlags 5).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 8 in File 1, and action 7
   (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 12; action 7 (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor),
   piece 12 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_IdleWhenDone(Thing *t) {
    t->moveFlags = 5;
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
    }
}

/* Steps its motion and hides the zombie when its countdown (two seconds, set by Zombie_DoorDelayStart) runs out.
   Runs every frame of action 7 (Zombie_UseDoor), step 2 (Zombie_DoorDelay), piece 1; you see the zombie wait at the
   door, then vanish through it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HideWhenTimerEnds(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (t->timer1 > 0) {
        if (--t->timer1 <= 0) {
            t->visible = 0; /* not drawn */
        }
    }
}

/* Steps its motion and, when its countdown (timer1, set by the piece before) ends, starts walking its route (action 1
   step 1, Zombie_WalkRoute).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 1; action 7 (Zombie_UseDoor),
   step 6 (Zombie_ComeInLinkedDoor), piece 1 in File 1, and action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor),
   piece 2 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitThenFollowRoute(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_EnterAction(t, 1, 1); /* to Zombie_WalkRoute */
    }
}

/* Action 7: goes on to the next piece, clears mark 1 of parts[33] and starts a motion with a wait of 0x3C frames (2
   seconds at 30 a second).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 4; action 7 (Zombie_UseDoor),
   step 6 (Zombie_ComeInLinkedDoor), piece 4 in File 1, and action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor),
   piece 8 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StartTimedMotion(Thing *t) {
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->act[2]++; /* on to the next piece */
    t->parts[33] &= 0xFE;
    Zombie_SetMotionBlend(t, VER(0x58, 0x33), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->timer2 = 0x3C;
}

/* Picks at random between lying and waiting (action 1 step 25, Zombie_LieWait) and walking its route slowly (step 26),
   and tells the other players (Enemy_SetEventCode with 0).
   Runs when a zombie of kind 9 ends a move: Enemy_SaveOldActionAndEnd runs the chooser of its kind
   (gZombieChoosersAfterMove).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ChooseLieOrSlowWalk(Thing *t) {
    if (random_number(1) & 1) {
        t->nextStep = 0x19;
    } else {
        t->nextStep = 0x1A;
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Action 1, step 13, piece 0: gives a zombie that has a target a random wait of 0 to 7 frames (under a quarter of a
   second).
   Called by Zombie_SetWait.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_RandomiseChaseWait(Thing *t) {
    if (t->target != NULL && t->act[2] == 0 && t->act[0] == ZOMBIE_ACT_MOVE) {
        switch (t->act[1]) {
        case 0xD:
            t->timer0 = random_number(1) & 7;
            break;
        }
    }
}

/* Answers 1 when the zombie has motion 111 (the one motion in its list, D_0023AE40), else 0. The answer is an offset:
   Zombie_WalkRouteTurnTimer adds it to the walk motion's number, so 1 plays the next motion along.
   Called by Zombie_WalkRouteTurnTimer, now and then while a zombie walks its route.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zombie_PickRandomMotion(Thing *t) {
    IdList2 list = D_0023AE40;
    s32 r = pick_random_available_motion(t, list.v);

    if (r != 0) {
        r -= 0x6E;
    }
    return r;
}

/* Answers 1 when the zombie is already reacting to a hit and its hit strength beats that reaction: in action 3
   step 0 (Zombie_Flinch) any strength above 0, in step 1 (Zombie_PlayFallBySide) above 1. Else 0.
   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_IsHitStrongerThan(Thing *t) {
    u8 v;

    if (t->act[0] != 3) {
        return 0;
    }
    switch (t->act[1]) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    default:
        return 0;
    }
    if (t->hitStrength > v) {
        return 1;
    }
    return 0;
}

/* Tells whether the zombie is in a down step (action 4, step 0, 2, 10 or 11: in File 1 Zombie_LieDowned,
   Zombie_LieThenGetUp, Zombie_Relocate and Zombie_RelocateOtherPose).
   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zombie_IsInDownedStep(Thing *t) {
    if (t->act[0] != ZOMBIE_ACT_DOWNED) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 0xA) {
        return 1;
    }
    return t->act[1] == 0xB;
}
