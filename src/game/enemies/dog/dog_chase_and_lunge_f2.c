// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_chase_and_lunge_f2.c */
/* File 2's dog: how it chases, turns round and lunges, what it does next, and how its motion moves it. */

#include "common.h"
#include "enums/floor_kind.h"
#include "dog_chase_and_lunge_f2.h"
#include "enums/act_dog.h"

/* match: gives back what it is given, so that the compiler adds two of the three sums in Dog_MoveByMotionStep in the
   other order; without it those two additions take their numbers the wrong way round.
   File 2 only. */
static inline f32 Identity_F32(f32 x) {
    return x;
}

/* Runs after its target; its time being up, the target close ahead or too far away, it chooses what to do next.
   Runs as entry 3 of the table that Dog_RunMoveActionF2 reads. */
void Dog_ChaseStepF2(ActorF2 *o) {
    ActorF2 *who = o->target;

    if (who == NULL) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Dog_ChangeMotion((Thing *)o, 6, 0.0f);
        Actor_SetTrackRestartMarks(o);
        if (o->prevAct[0] != 1 || o->prevAct[1] != 3) {
            Enemy_UpdateChaseGoal(o, 0);
        } else {
            Enemy_UpdateChaseGoal(o, 1);
        }
        break;
    case 1:
        if (--o->timer1 < 0) {
            Dog_ChooseNextAction(o);
        } else if (Enemy_IsPlayerHidden((Thing *)o, who->kind) == 0 && o->targetAngle < 0x2000 &&
                   o->targetAngle > -0x2000 && o->targetDist < 200.0f) {
            Dog_ChooseNextAction(o);
        } else if (o->targetDist > 500.0f) {
            Dog_ChooseNextAction(o);
        } else if (gNavNodeCount > 0) {
            o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], 0x16C);
            Enemy_UpdateChaseGoal(o, 1);
        } else {
            o->rot[1] += S16_ClampAbs(o->targetAngle, 0x16C);
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].speed);
        break;
    }
    Dog_UpdateHeadTrack(o, 1);
}

/* Turns round to its target in one motion (frames 6 to 30), then goes on with an action it had chosen: a move, or an
   attack when the step began at its piece 10.
   Runs as entry 7 of the table that Dog_RunMoveActionF2 reads. */
void Dog_StepTurnRound(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Dog_ChangeMotion((Thing *)o, 0xF, 0.0f);
        o->turnStep = o->targetAngle / 23 * gFrameStep;
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->motionFrame >= 34.0f) {
            Dog_StartAction(o, 1, o->act[3]);
        } else if (o->motionFrame > 6.0f && o->motionFrame < 30.0f) {
            o->rot[1] += o->turnStep;
        }
        break;
    case 10:
        o->act[2]++;
        Dog_ChangeMotion((Thing *)o, 0xF, 0.0f);
        o->turnStep = o->targetAngle / 23 * gFrameStep;
        break;
    case 11:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->motionFrame >= 34.0f) {
            Dog_StartAction(o, 2, o->act[3]);
        } else if (o->motionFrame > 6.0f && o->motionFrame < 30.0f) {
            o->rot[1] += o->turnStep;
        }
        break;
    }
    Dog_UpdateHeadTrack(o, 0);
}

/* Turns to its target, lunges at it, and holds it when it catches it.
   Runs as entry 1 of the table that Dog_RunAttackActionF2 reads. */
void Dog_StepTurnAndLunge(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Dog_ChangeMotion((Thing *)o, 0x12, 0.0f);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        o->rot[1] += S16_ClampAbs(o->targetAngle, 0x71C);
        break;
    case 2:
        o->act[2]++;
        o->contactFlags &= 0xFE;
        Attack_StartFromList(o, 0x12, 1);
        Dog_ChangeMotion((Thing *)o, 0x13, 0.0f);
        o->rot[1] += S16_ClampAbs(o->targetAngle, 0x71C);
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            Dog_ChooseNextAction(o);
        } else if (o->grabAnswer == 1 && Enemy_TakeCachedTarget(o) != 0) {
            o->enemyFlags |= 0x2000;
            Dog_StartAction(o, 2, 2);
        } else if (o->motionFrame < 12.0f) {
            o->rot[1] += S16_ClampAbs(o->targetAngle, 0x71C);
        }
        break;
    }
}

/* Chooses the next step: without a target that interests it, an idle one; after an attack on a target that is close and
   in front of it, a wait; else by distance. After a run it slows down first (step 5), and a target more than an eighth
   of a turn to either side has it turn first (step 7).
   Runs when Dog_BiteHeldTarget, Dog_ChaseStepF2, Dog_ChooseAfterHitF2 and 7 more call it.
   Name: from a fan's label list. */
void Dog_ChooseNextAction(ActorF2 *o) {
    if (o->target == NULL || o->interest[o->targetIsNpc][o->targetIndex] <= 249) {
        Dog_PickIdleStepF2(o);
        return;
    }
    o->prevAct[0] = o->act[0];
    o->prevAct[1] = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (o->prevAct[0] == 2 && o->targetDist < 200.0f && o->targetAngle <= 0x1FFF && o->targetAngle > -0x2000) {
        o->act[0] = DOG_ACT_RUN_MOVE_ACTION_F2;
        o->act[1] = 6;
        o->act[3] = random_number(1) & 1;
    } else {
        Dog_ChooseAction(o);
        if (o->prevAct[0] == DOG_ACT_RUN_MOVE_ACTION_F2 && o->prevAct[1] == 4 &&
            o->act[0] == DOG_ACT_RUN_MOVE_ACTION_F2 && o->act[1] != 4) {
            o->act[3] = o->act[1];
            o->act[0] = DOG_ACT_RUN_MOVE_ACTION_F2;
            o->act[1] = 5;
        } else if (!(o->act[0] == DOG_ACT_RUN_MOVE_ACTION_F2 && o->act[1] == 7) &&
                   (o->targetAngle > 0x2000 || o->targetAngle <= -0x2001)) {
            if (o->act[0] == 2) {
                o->act[2] = 10;
            } else {
                o->act[2] = 0;
            }
            o->act[3] = o->act[1];
            o->act[0] = DOG_ACT_RUN_MOVE_ACTION_F2;
            o->act[1] = 7;
        }
    }
    Dog_StartStepTimers(o);
    o->tellOthers = 1;
}

/* Moves the dog by its motion's step, turned by its heading and scaled by its size (not when its step
   says so); while it leaps it keeps to the height of the floor, and while it drops in it is drawn out or in along the
   ground so that the leap covers the reach its set asks for.
   Runs when Dog_Update calls it. */
void Dog_MoveByMotionStep(ActorF2 *o) {
    Mat44 turn;
    Mat44 scale;

    flmatInit(&turn);
    if (o->act[0] == 2 && o->act[2] != 0 && (o->act[1] == 0 || o->motion == 0x26)) {
        Mtx_SetAngles(0, o->rot[1], o->rot[2], &turn);
        /* here unkC5C is the floor height of the frame before */
        if (o->rot[0] != 0 && o->floorKind != FLOOR_KIND_NONE && o->unkC5C != o->floorY) {
            o->pos[1] += o->floorY - o->unkC5C;
            o->unkC5C = o->floorY;
        }
    } else {
        Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], &turn);
    }
    if (o->act[0] == DOG_ACT_RUN_HIDDEN_ACTION_F2 && o->act[1] == 3) {
        flmatMakeScale(&scale, o->unkC5C, 1.0f, o->unkC5C); /* and here the reach of the drop-in */
        flmatMul33_2(&turn, &scale);
    } else if (!(o->moveFlags & 8)) {
        flmatMakeScale(&scale, o->scaleX, 1.0f, o->scaleZ);
        flmatMul33_2(&turn, &scale);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(o->velocity, o->rootMove, &turn);
    o->velocity[0] *= o->moveScale;
    o->velocity[1] *= o->moveScale;
    o->velocity[2] *= o->moveScale;
    o->pos[0] += o->velocity[0];
    o->pos[1] = Identity_F32(o->pos[1] + o->velocity[1]);
    o->pos[2] = Identity_F32(o->pos[2] + o->velocity[2]);
}

/* Holds on to the target it has grabbed (motion kind 0xB0) and bites it four times, until it is kicked off or the
   target gets free.
   Runs as entry 2 of the table that Dog_RunAttackActionF2 reads.
   Name: from a fan's label list. */
void Dog_BiteHeldTarget(ActorF2 *o) {
    ActorF2 *target = (ActorF2 *)o->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    o->moveFlags |= 4;
    o->enemyFlags |= 0x2000;
    switch (o->act[2]) {
    case 0:
        o->moveFlags |= 1;
        if (target->motionKind != 0xB0) {
            Dog_ChooseNextAction(o);
        } else {
            o->act[2]++;
            o->skipRootMotion = 1;
            Dog_ChangeMotion((Thing *)o, 0x14, 24.0f);
            Actor_SetTrackRestartMarks(o);
            o->timer1 = 4;
            ofs = gDogBiteOffset;
            if (target->set == 1) {
                ofs.z = -166.0f;
            } else if (target->set == 6) {
                ofs.z = -178.0f;
            }
            ofs.z += D_00249298;
            Vec3_Scale(&ofs.x, &ofs.x, target->scaleZ);
            flvecRotY(&ofs.x, D_0024928C * (s32)(u16)o->rot[1] / 65536.0f);
            o->pos[0] = target->pos[0] + ofs.x;
            o->pos[2] = target->pos[2] + ofs.z;
        }
        break;
    case 1:
        o->moveFlags |= 1;
        if (o->grabAnswer == 5) {
            o->act[2] = 3;
            o->hp -= 500;
            if (o->hp <= 0) {
                o->hp = 1;
            }
            Enemy_SendChangedMessage(o, 8);
            Dog_ChangeMotion((Thing *)o, 0x16, 0.0f);
        } else if (o->grabAnswer == 4 || target->motionKind != 0xB0) {
            o->act[2] = 3;
            o->skipRootMotion = 1;
            Dog_ChangeMotion((Thing *)o, 0x15, 0.0f);
        } else if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) == 2 && --o->timer1 <= 0) {
            o->act[2] = 2;
            target->grabAnswer = 0x63;
        }
        break;
    case 2:
        o->act[2]++;
        o->skipRootMotion = 1;
        Dog_ChangeMotion((Thing *)o, 0x15, 0.0f);
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            if (o->hp <= 0 && gEnemySets[o->set].respawn == 1) {
                Dog_StartAction(o, 4, 5);
            } else if (o->hp > 0 && o->motion == 0x15) {
                o->act[2]++;
            } else {
                Dog_StartAction(o, 4, 1);
            }
        }
        break;
    case 4:
        o->act[2]++;
        o->rot[0] = -o->rot[0];
        o->rot[1] += -0x8000;
        Dog_ChangeMotion((Thing *)o, 0x24, 102.0f);
        Dog_StartAction(o, 4, 2);
        break;
    }
}

/* Walks along its route until its time is up, then picks another idle step; a target it notices makes it choose what to
   do.
   Runs as entry 1 of the table that Dog_RunMoveActionF2 reads. */
void Dog_RoamStepF2(ActorF2 *o) {
    s16 add;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Dog_ChangeMotion((Thing *)o, 5, 0.0f);
        Actor_SetTrackRestartMarks(o);
        if (o->motion != 5) {
            add = o->motionLoopFrame; /* the frames before the walk repeats */
            o->timer1 += add;
        }
        if (o->prevAct[0] != 1 || o->prevAct[1] != 1) {
            Enemy_UpdateRouteGoal(o, 0, o->routeGroup);
        } else {
            Enemy_UpdateRouteGoal(o, 1, o->routeGroup);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[o->speedRow].speed);
        if (--o->timer1 < 0 && o->motionFrame == 70.0f) {
            Dog_PickIdleStepF2(o);
        } else if (Enemy_PickTarget(o, 0xFA) != 0) {
            Dog_ChooseByDistance(o);
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(o, 1, o->routeGroup);
            o->rot[1] += S16_ClampAbs(Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], 0x16C);
        }
        break;
    }
    Dog_UpdateHeadTrack(o, 0);
}

/* Runs at its target; when it has run past it, it turns to it and runs on.
   Runs as entry 4 of the table that Dog_RunMoveActionF2 reads. */
void Dog_StepRunToTarget(ActorF2 *o) {
    ActorF2 *who = o->target;
    s32 hit;
    s32 blocked;

    if (who == NULL) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        /* it comes out of an about-turn, whose animation ends facing the other way */
        if (o->motion == 0xD || o->motion == 0xC) {
            o->rot[1] += -0x8000;
        }
        Dog_ChangeMotion((Thing *)o, 7, 0.0f);
        Actor_SetTrackRestartMarks(o);
        ((DogRun *)o)->runFrame = (u32)((TrackedCharF2 *)o)->track[0].unk8;
        if (o->prevAct[0] != 1 || o->prevAct[1] != 4) {
            Enemy_UpdateChaseGoal(o, 0);
        } else {
            Enemy_UpdateChaseGoal(o, 1);
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn1[o->speedRow].speed);
        blocked = Coll_IsBlockedOnGrid0(o->pos, who->pos, 0x24FFFF, 0, &hit);
        if (--o->timer1 < 0) {
            Dog_ChooseNextAction(o);
        } else if (blocked == 0 && o->targetAngle < 0x2000 && o->targetAngle > -0x2000 && o->targetDist < 300.0f) {
            Dog_ChooseNextAction(o);
        } else if (blocked == 0 && flAbs(o->pos[1] - who->pos[1]) < 100.0f &&
                   (o->targetAngle > 0x4000 || o->targetAngle < -0x4000) && o->targetDist > 300.0f) {
            if (o->targetAngle > 0x6000 || o->targetAngle < -0x6000) {
                o->act[2] = 4;
                Dog_StartTurnToTarget(o);
            } else {
                o->act[2] = 3;
                Dog_StartTurnToTargetSide(o);
            }
        } else if (gNavNodeCount > 0) {
            o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->turnSpeed2);
            Enemy_UpdateChaseGoal(o, 1);
        } else {
            o->rot[1] += S16_ClampAbs(o->targetAngle, o->turnSpeed2);
        }
        break;
    case 3:
        o->rot[1] += o->turnStep;
        if (o->targetAngle < 0x2000 && o->targetAngle > -0x2000) {
            o->act[2] = 1;
            Dog_ChangeMotion((Thing *)o, 7, ((DogRun *)o)->runFrame);
            Actor_SetTrackRestartMarks(o);
        } else {
            Actor_AdvanceMotionTracks(o, 1.0f);
        }
        break;
    case 4:
        if ((s8)Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn1[o->speedRow].speed) > 0) {
            o->act[2] = 1;
            o->rot[1] += -0x8000;
            o->skipRootMotion = 1;
            Dog_ChangeMotion((Thing *)o, 7, ((DogRun *)o)->runFrame);
            Actor_SetTrackRestartMarks(o);
        }
        break;
    }
    Dog_UpdateHeadTrack(o, 1);
}
