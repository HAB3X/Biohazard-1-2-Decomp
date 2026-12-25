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




/* Action 1, step 6, piece 0: starts a motion (picking it again unless its last step was 6) and a one-second wait.
   Held in row 0 of D_00249D68.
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

/* Action 1, step 9, piece 1: turns toward its target and, when the target is close, grabs at it (action 2, step
   5).
   Held in row 1 of D_00249D70.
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
    Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
}

/* Action 1, step 11, piece 0: goes on to the next piece, sets its wait to its enemy set's seconds and plays
   the motion its action argument names.
   Runs every frame it is in action 1 (Zombie_Move), step 11 (Zombie_HoldPose), piece 0.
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

/* Action 1, step 11, piece 1: steps its motion and counts its wait down, then picks what to do next; goes on to
   piece 2 when a target is within 300 game units.
   Runs every frame it is in action 1 (Zombie_Move), step 11 (Zombie_HoldPose), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldPoseLoop(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_SaveOldActionAndEnd(t);
        return;
    }
    if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 300.0f) {
        t->act[2]++; /* on to the next piece */
        t->timer0 = Enemy_RollWaitFrames(t->waitRow);
    }
}

/* Action 1, step 12, piece 0: goes on to the next piece, sets a wait of 30 frames for each unit of its
   parameter and starts its lying motion at a random frame.
   Runs every frame it is in action 1 (Zombie_Move), step 12 (Zombie_LieStill), piece 0.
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
   walking.
   Held in row 0 of D_00249D78.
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

/* Action 1, step 20, piece 0: takes the home point of its enemy set as its goal and starts walking.
   Held in row 0 of D_00249D88.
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

/* Action 1, step 23, piece 1: heads for the current point of its route, turning toward it.
   Held in row 1 of D_00249D90.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FollowRouteLoop(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->turnSpeed);
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 24, piece 0: shows the zombie where its enemy set places it and starts its idle motion.
   Held in row 0 of D_00249D98.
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
   (action 2, step 7) when a target is within 230 game units.
   Held in row 1 of D_00249D98.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StandAtPlacementWait(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        t->timer1 = 0;
        if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 230.0f) {
            Enemy_EnterAction(t, 2, 7);
        }
    }
}

/* Action 1, step 25, piece 0: goes on to the next piece and starts its lying motion.
   Runs every frame it is in action 1 (Zombie_Move), step 25 (Zombie_LieWait), piece 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieWaitStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Action 1, step 25, piece 1: steps its motion and counts its wait down at each loop of it, then goes on when
   the wait runs out.
   Runs every frame it is in action 1 (Zombie_Move), step 25 (Zombie_LieWait), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieWaitLoop(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++; /* on to the next piece */
        t->timer0 = Enemy_RollWaitFrames(t->waitRow);
    }
}

/* Action 1, step 25, piece 2: counts its wait down and, when it ends, picks what to do next or goes back to
   the previous piece.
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
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Action 1, step 26, piece 0: goes on to the next piece, starts walking and heads for the current point of
   its route.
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

/* Action 1, step 26, piece 1: steps its motion while turning slowly toward its route goal, then picks what to
   do next when its wait ends.
   Runs every frame it is in action 1 (Zombie_Move), step 26 (Zombie_SlowRouteWalk), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SlowRouteWalkLoop(Thing *t) {
    StepsTimerView *v = (StepsTimerView *)t;

    Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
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

/* Action 1, step 29, piece 0: makes the route node nearest its target its goal and starts its motion, or picks
   what to do next when it has no target.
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

/* Action 1, step 29: when its motion ends, picks what to do next.
   Runs every frame it is in action 1 (Zombie_Move), step 29 (Zombie_GoToTargetNode), piece 4.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoToTargetNodeFinish(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        Enemy_EndAction(t);
    }
}

/* Starts its idle motion, then starts the half-turn grab (action 2 step 6, Zombie_HalfTurnGrab) once its flag is set.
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (t->enemyFlags & 0x800) {
            Enemy_EnterAction(t, 2, 6); /* to Zombie_HalfTurnGrab */
        }
        break;
    }
}

/* Action 1, step 36, piece 1: steps its motion and counts its wait down, then goes on.
   Held in row 1 of D_00249DC0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LieForAWhileCountdown(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        if (t->enemyFlags & 0x800) {
            Enemy_EndAction(t);
        } else {
            Enemy_SaveOldActionAndEnd(t);
        }
    }
}

/* Action 2 (grab): waits while it holds its target; when the target breaks free the zombie loses 10 health (but
   never its last), and when its wait runs out it lets go itself.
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
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        if (--t->timer1 < 0) {
            t->act[2] = 5;
            partner->grabAnswer = 0x63;
            Zombie_SetMotionBlend(t, VER(0x4B, 0x27), 0);
        }
    }
}

/* Action 2, step 3, piece 0: goes on to the next piece, starts its turning motion and remembers its facing.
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

/* Action 2, step 3: turns toward the heading it noted in fixed steps and, when it is there, goes on to the next
   piece.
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

/* Action 2, step 3: steps its motion at a speed that depends on the zombie and, when it ends, picks what to do next.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 3 (Zombie_TurnGrab), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_TurnGrabEnd(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
        Enemy_StartAction1ByOnline(t);
    }
}

/* Action 2, step 6, piece 0: starts one of two turning motions, by whether its target is behind it.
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

/* Action 2, step 7, piece 0: starts its approach to the place of its enemy set: arms a six second timer, raises
   its event flag if it is still down and sets the speeds that bring it to that place, shifted by a fixed offset
   turned to its heading, in 16 steps.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 7 (Zombie_HopToSetPlace), piece 0 in File 1, and action 2
   (Zombie_RunGrab), step 7 (func_0067B130), piece 0 in File 2.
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

/* Action 2, step 10, piece 0: starts a fall: goes on to the next piece with a downward speed of 12, plays
   its motion from frame 50 and shows the landing effect.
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

/* Action 2, step 10, piece 1: falls with its motion held, gaining 4.5 of speed each frame up to 300; when it
   reaches the floor it goes on to the next piece.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 10 (Zombie_Drop), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_FallToFloor(Thing *t) {
    u8 kind;
    f32 floor;
    f32 y;
    f32 vy;

    Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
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

/* Action 2, step 10, piece 2: stops falling and steps its motion; when it ends it gets up (action 4 step 3,
   Zombie_GetUpNoBlend).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 10 (Zombie_Drop), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_LandThenGetUp(Thing *t) {
    t->noFloor = 0;
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        Enemy_EnterAction(t, 4, 3); /* to Zombie_GetUpNoBlend */
    }
}

/* Marks its enemy set as in trouble (one status bit) and runs the function of its current piece.
   Runs every frame it is in action 3 in File 1, and action 3 in File 2.
   File 1: Steps (gZombieHurtSteps): 0 Zombie_Flinch, 1 Zombie_PlayFallBySide, 2 Zombie_RecoverFromHit, 3
   Zombie_ReactByHitSide, 4 Zombie_StandUp, 5 Zombie_PlayHitMotion, 6 Zombie_StartDownMotion, 7 Zombie_LieForTenUpdates,
   8 Zombie_StartDownMotionLate. File 2: Steps (gZombieHurtSteps): 0 Zombie_Flinch, 1 Zombie_PlayFallBySide, 2
   Zombie_FallAction, 3 Zombie_FallActionFromStart, 4 Zombie_FallBySide, 5 Zombie_ThrownOff, 6
   Zombie_PlayMotion3FThenEnd, 7 Zombie_StartDownMotion, 8 Zombie_LieForTenUpdates, 9 Zombie_StartDownMotionLate.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_MarkSetAndRunStep(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    gZombieHurtSteps[t->act[1]](t);
}

/* Action 3 (hit reaction), step 0: binds the zombie's cached target and plays the motion its action argument names,
   then picks what to do next when the motion ends.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* Action 3 (hit reaction): binds the zombie's cached target and plays the fall motion for the side it was hit on,
   then picks what to do next.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* Action 3: sets its recovery flags, plays its first falling motion, then goes down (action 4 step 8, Zombie_Reappear).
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 4, 8); /* to Zombie_Reappear */
        }
        break;
    }
}

/* Action 3: plays its second falling motion from frame 46, then goes down (action 4 step 9, Zombie_FadeOutBody).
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 4, 9); /* to Zombie_FadeOutBody */
        }
        break;
    }
}

/* Action 4, step 1: gets up from its first lying pose: plays the motion, marks its enemy set ready to respawn and
   goes back to idling when the motion ends.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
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

/* Action 4, step 4: gets up from its second lying pose: plays the motion, marks its enemy set ready to respawn and goes
   back to idling when the motion ends.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* Action 4, step 5: gets up from its third lying pose: plays the motion, marks its enemy set ready to respawn and goes
   back to idling when the motion ends.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* Action 4, step 6: gets up from the pose its parameter names: plays the motion, marks its enemy set ready to respawn
   and goes back to idling when the motion ends.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* Hides the zombie, moves it to piece 2 and starts its waiting motion.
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

/* Waits in its lying motion until its enemy set may start, then, after the set's seconds, gets up (action 4, step
   0xC).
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* Waits in its other lying motion until its enemy set may start, then, after the set's seconds, starts action 4,
   step 1.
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 1); /* to Zombie_GetUpPoseA */
        }
        break;
    }
}

/* Waits in one of two lying motions (its parameter picks) until its enemy set may start, then, after the set's
   seconds, starts action 4 step 6 (Zombie_GetUpPoseD).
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 6); /* to Zombie_GetUpPoseD */
        }
        break;
    }
}

/* Waits in its other lying motion until its enemy set may start, then, after the set's seconds, goes to action 1,
   step 9; it also tells the other players.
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
            FIELD(t, s8, VER(0xC2B, 0xC48)) = 0xC;
            Enemy_SendChangedMessage(t, 0x32);
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 1, 9); /* to Zombie_ReachForTarget */
        }
        break;
    }
}

/* Starts its lying motion and goes straight to lying in wait (action 1 step 30, Zombie_LieInWait); its later pieces
   wait for its enemy set and the set's seconds, then start the reaching grab (action 2 step 5, Zombie_ReachGrab).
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
        t->act[1] = 0x1E;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            FIELD(t, s8, VER(0xC2B, 0xC48)) = 0xC;
            Enemy_SendChangedMessage(t, 0x32);
        }
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 2, 5); /* to Zombie_ReachGrab */
        }
        break;
    }
}

/* Starts holding a pose (action 1 step 11, Zombie_HoldPose): sets its movement flags and tells the other players.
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

/* Shows the zombie, starts its walking motion and then holds it.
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        return;
    }
}

/* Action 5, waiting step of a zombie that drops in: stays hidden until its enemy set may start, waits the set's
   seconds, then shows it dropping (action 2 step 10, Zombie_Drop).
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
   waits the set's seconds, then starts action 1 step 33 (Zombie_IdleThenHalfTurnGrab).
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 0x3C / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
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
   in File 2.
   Steps: None, listed at Zombie_MarkSetAndRunStep above.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_GoThroughDoor(Thing *t) {
    gZombieGoThroughDoorPieces[t->act[2]](t);
}

/* Piece 0 of going through a door: goes on to the next piece, sets a flag, starts a motion and clears a state
   byte.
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

/* Action 7: when its motion ends, starts its next motion and sets its sideways speed.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 6 in File 1, and action 7
   (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 10; action 7 (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor),
   piece 10 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StartSidestepWhenDone(Thing *t) {
    t->moveFlags = 5;
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Zombie_SetMotionBlend(t, VER(0x58, 0x33), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        Zombie_SetSideSpeedFromFacing(t);
    }
}

/* Action 7: steps its motion and, when it ends, goes on to the next piece and starts its idle motion.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 8 in File 1, and action 7
   (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 12; action 7 (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor),
   piece 12 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_IdleWhenDone(Thing *t) {
    t->moveFlags = 5;
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
    }
}

/* Steps its motion and hides the zombie when its countdown runs out.
   Held in row 1 of D_00249DE0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HideWhenTimerEnds(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (t->timer1 > 0) {
        if (--t->timer1 <= 0) {
            t->visible = 0; /* not drawn */
        }
    }
}

/* Steps its motion and, when a countdown ends, starts walking its route (action 1 step 1, Zombie_WalkRoute).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInDoor), piece 1; action 7 (Zombie_UseDoor),
   step 6 (Zombie_ComeInLinkedDoor), piece 1 in File 1, and action 7 (Zombie_UseDoor), step 4 (Zombie_ComeInByDoor),
   piece 2 in File 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_WaitThenFollowRoute(Thing *t) {
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_EnterAction(t, 1, 1); /* to Zombie_WalkRoute */
    }
}

/* Action 7: goes on to the next piece, clears its stop flag and starts a motion with a wait.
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
   and tells the other players.
   Held in row 9 of gZombieChoosersAfterMove, which Enemy_SaveOldActionAndEnd runs.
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

/* Action 1, step 13, piece 0: gives a zombie that has a target a random wait of 0 to 7.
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

/* Picks one motion at random from a short list, or none.
   Called by Zombie_WalkRouteTurnTimer.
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

/* Tells whether the zombie is answering a hit (action 3 step 0 (Zombie_Flinch) or 1) that is stronger than the number
   given.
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

/* Tells whether the zombie is in a down step (action 4, step 0, 2, 0xA or 11).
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
