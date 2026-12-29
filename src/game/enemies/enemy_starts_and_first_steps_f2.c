// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_starts_and_first_steps_f2.c */
/* How File 2's enemies of types 12, 16, 48 and 58 start, and the steps in which types 12, 16, 18, 41 and 60 wait,
   chase, get up, drop in and spark. */

#include "common.h"
#include "enemy_starts_and_first_steps_f2.h"
#include "options.h"
#include "enums/scenario.h"

/* Starts an enemy of type 12: 400 units over the floor, with the hit shape of its type. It waits for a target; four in
   five play one of their other motions first.
   Runs as entry 0 of the table that Enemy12_Update reads. */
void Enemy12_Start(ActorF2 *o) {
    u8 kind;

    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->hitShape = D_002496FC[0];
    *(FourFloats *)o->bodySphere = *D_00249700[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->bodySphere;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x1040;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    ((DrawObjFull *)o)->aimBone = 3;
    ((DrawObjFull *)o)->lookBone = 0x14;
    o->unkD00 = 0;
    o->unkD14 = 0;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    memset(&o->prevAct[0], 0, 4);
    memset(&o->timer0, 0, 8);
    Enemy12_SetAction(o, 1, 0);
    o->act[3] = o->set % 5;
    o->act[2] = o->act[3] == 0 ? 0 : 2;
    o->pos[1] = 400.0f + Coll_GetFloorHeight(o->pos, &kind, 0xFF);
    start_motion_on_all_tracks_set_two((DrawObjFull *)o, 0x64, 0.0f, 0.0f);
    Actor_SetTrackRestartMarks(o);
}

/* Plays its motions, and in between goes for a target it can reach: two times of three by the second way.
   Runs as entry 0 of the table that Enemy_StepDispatch reads. */
void Enemy12_StepWatchForTarget(ActorF2 *o) {
    void *who;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Actor_PlayMotionOnAllTracks(o, 0x64);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            if (--o->timer0 < 0) {
                o->act[2]++;
            }
        } else if (--o->timer1 < 0) {
            who = o->target;
            if (Enemy_PickTarget(o, 0xFA) != 0 && who != NULL &&
                Enemy_NoticesCharacter(o, who, 0x10000, 0x13, 150.0f) != 0) {
                if (random_number(1) % 3 != 0) {
                    Enemy12_SetAction(o, 2, 0);
                } else {
                    Enemy12_SetAction(o, 1, 1);
                }
            }
        }
        break;
    case 2:
        o->act[2]++;
        Actor_PlayMotionOnAllTracks(o, (random_number(1) & 3) + 0x65);
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0;
        }
        break;
    }
}

/* Starts an enemy of type 16, dead when its set is.
   Runs as entry 0 of the table that Enemy16_Update reads. */
void Enemy16_Start(ActorF2 *o) {
    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->castsShadow = 0;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->shadowDef = D_00249C34[0];
    o->hitShape = D_00249C38[0];
    *(FourFloats *)o->bodySphere = *D_00249C3C[0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->bodySphere;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->enemyFlags |= 0x50;
    o->enemyFlags |= 0x201;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    ((DrawObjFull *)o)->aimBone = 12;
    ((DrawObjFull *)o)->lookBone = 12;
    o->unkD00 = 0;
    o->unkD14 = 0;
    memset(&o->prevAct[0], 0, 4);
    memset(&o->timer0, 0, 8);
    o->unkC5C = o->sightRange;
    o->chaseRange = 300.0f;
    o->unkBD8 = 400.0f;
    o->turnSpeed = 0x5B;
    o->turnSpeed2 = 0xB6;
    if (gEnemySets[o->set].dead & 3) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 5;
        o->act[3] = 0;
        o->hp = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        Enemy16_SetStepTimer(o);
        o->tellOthers = 1;
    }
    Enemy16_StartFirstMotion(o);
    Actor_StartFollowEffect(o, 4);
}

/* Runs after its target along the nav points; a target it has nearly caught up with is attacked.
   Runs as entry 3 of the table that Enemy16_RunMoveAction reads. */
void Enemy16_StepChase(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Char_StartMotionIfNew((DrawObjFull *)o, 2, 0.0f);
        Actor_SetTrackRestartMarks(o);
        if (gNavNodeCount > 0) {
            if (o->prevAct[0] != 1 || o->prevAct[1] != 3) {
                Enemy_UpdateChaseGoal(o, 0);
            } else {
                Enemy_UpdateChaseGoal(o, 1);
            }
        }
        break;
    case 1:
        if (--o->timer1 < 0 || o->targetDist < 250.0f) {
            Enemy16_ChooseStep(o);
        } else {
            if (gNavNodeCount > 0) {
                o->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(o->pos, o->goalPos) - o->rot[1], o->turnSpeed2);
                Enemy_UpdateChaseGoal(o, 1);
            } else {
                o->rot[1] += S16_ClampAbs(o->targetAngle, o->turnSpeed2);
            }
            if (o->unkBBB != 0) {
                if ((o->prevTargetDist > 400.0f && o->targetDist <= 400.0f) ||
                    (o->prevTargetDist > 300.0f && o->targetDist <= 300.0f)) {
                    Enemy16_SpawnSurfaceEffect(o);
                }
            }
        }
        Actor_AdvanceMotionTracks(o, gEnemySpeedsColumn1[o->speedRow].speed);
        break;
    }
}

/* Starts an enemy of type 48, dead when its set is; in one room of scenario 40 by the scenario's flag and its place.
   Runs as entry 0 of the table that Enemy48_Update reads. */
void Enemy48_Start(ActorF2 *o) {
    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->knockDown = 0;
    o->enemyFlags |= 0x201;
    o->node = 0xFF;
    o->nextNode = 0xFF;
    ((DrawObjFull *)o)->collMask = 0x20FFFF;
    ((DrawObjFull *)o)->collMask2 = 0;
    o->shadowDef = 0;
    o->hitShape = D_0024A3F0;
    ((DrawObjFull *)o)->aimBone = 0;
    ((DrawObjFull *)o)->lookBone = 0;
    memset(&o->prevAct[0], 0, 4);
    memset(&o->timer0, 0, 8);
    if (gEnemySets[o->set].dead & 3) {
        Enemy_PlayOrContinueMotion(o, 2);
        o->act[0] = 4;
        o->act[1] = o->deathStep;
        o->act[2] = 0;
        o->act[3] = 0;
        o->hp = 0;
        o->visible = 0;
    } else {
        o->act[0] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        if (gOptions.scenario == SCENARIO_WILD_THINGS && gOptions.room == 16) {
            if (gEventFlags[2] & 0x200000) {
                o->act[1] = 2;
            } else if (Enemy_IsPointWithinRange(&D_0074E948.x, o->pos, 70.0f) != 0) {
                o->act[1] = 0;
            } else {
                o->act[1] = 1;
            }
        } else {
            o->act[1] = 2;
        }
        Enemy_PlayOrContinueMotion(o, 0);
        Actor_SetTrackRestartMarks(o);
        Enemy_ResetTimersForAction(o);
    }
    o->timer2 = 0;
    o->contactFlags |= 1;
    o->tellOthers = 1;
}

/* Starts an enemy of type 58 with the shapes of its variant.
   Runs as entry 0 of the table that Enemy_RunActionAndRestorePos reads. */
void Enemy58_Start(ActorF2 *o) {
    o->castsShadow = 0;
    o->noHitTimer = 0xFF;
    flmatInit((Mat44 *)o->mtx);
    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    flmatSetTrans((Mat44 *)o->mtx, o->pos[0], o->pos[1], o->pos[2]);
    o->enemyFlags |= 0x170F;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    ((DrawObjFull *)o)->aimBone = 0;
    ((DrawObjFull *)o)->lookBone = 0;
    memset(&o->prevAct[0], 0, 4);
    memset(&o->timer0, 0, 8);
    if (o->unk4 >= 4) {
        o->unk4 = 4;
    }
    o->params[0] = D_0073F2D0[o->unk4].a;
    o->params[1] = D_0073F2D0[o->unk4].b;
    o->params[2] = D_0073F2D0[o->unk4].shape;
    o->params[3] = D_0073F2D0[o->unk4].shadow;
    D_0073F170[o->unk4](o);
    o->shadowDef = D_24A1A8[o->params[3]];
    o->hitShape = D_0073F2B8[o->params[2]];
    if (o->hp <= 0) {
        o->act[0] = 3;
        o->act[1] = o->act[2] = o->act[3] = 0;
    } else {
        o->act[0] = 1;
        o->act[1] = o->act[2] = o->act[3] = 0;
    }
}

/* Turns round when it lies the other way and gets up; then it chooses its next step by its target, moves on, or
   dies.
   Runs as entry 1 of the table that Enemy18_RunDeathAction reads. */
void Enemy18_StepGetUp(ActorF2 *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->motion == 0x18) {
            o->rot[1] += -0x8000;
            o->act[2] = 11;
        }
        Actor_ChangeMotion(o, 0x12, 0.0f);
        break;
    case 1:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            if (o->hp > 0) {
                hand_actor_over_to_target(o);
            } else if (o->unk5 == 0) {
                Enemy_ChangeAction(o, 3, 0);
            } else {
                Enemy_ChangeAction(o, 3, 4);
            }
        }
        break;
    case 10:
        o->act[2]++;
        o->rot[1] += -0x8000;
        Actor_ChangeMotion(o, 0x12, 0.0f);
        break;
    case 11:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            if (o->hp > 0) {
                if (o->unk5 == 0 && o->unk4 == 0 && o->unkBBB >= o->params[0] + 1) {
                    Enemy_ChangeAction(o, 1, 10);
                } else {
                    Enemy_ChangeAction(o, 1, 3);
                }
            } else if (o->unk5 == 0) {
                Enemy_ChangeAction(o, 3, 0);
            } else {
                Enemy_ChangeAction(o, 3, 4);
            }
        }
        break;
    }
}

/* Hidden until its set is let go; then it falls to the floor, shakes the screen with a cloud of dust, and goes on.
   Runs as entry 0 of the table that Enemy41_RunDropInAction reads. */
void Enemy41_StepDropIn(ActorF2 *o) {
    o->moveFlags = 0xB;
    o->noHitTimer = 0xFF;
    o->noFloor = 1;
    o->unkC55 = 0;
    switch (o->act[2]) {
    case 0:
        if (gEnemySetsReleased[o->set].v != 0) {
            o->act[2]++;
            o->act[3] = 0;
            o->visible = 1;
            o->castsShadow = 1;
            o->hiddenStep = 0;
            o->unkD54[1] = -2.0f;
            o->accel[1] = -3.0f;
            Enemy41_StartMotion((Thing *)o, 0x18, 0, 0.0f, 0.0f);
            Actor_ClearTrackRestartMarks(o);
            o->tellOthers = 0x1E;
        } else {
            o->visible = 0;
            o->castsShadow = 0;
        }
        break;
    case 1:
        o->pos[1] += o->unkD54[1];
        o->unkD54[1] += o->accel[1];
        if (o->pos[1] <= o->floorY) {
            o->act[2]++;
            o->pos[1] = o->floorY;
            o->contactFlags |= 1;
            Enemy41_StartMotion((Thing *)o, 0x19, 0, 0.0f, 0.0f);
            Actor_ClearTrackRestartMarks(o);
            Camera_ShakeByKeys(0, 0, 2.0f, 30 / gFrameStep, 0);
            Effect_SpawnWithCounter(0x81, o->mtx, 0, 0);
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0) {
            o->unkC55 = 1;
            Enemy41_ChooseNext(o);
        }
        break;
    }
}

/* Gives off a spark and a flash with one of two sounds by the scenario, then hums, and is ready again after 3
   seconds.
   Runs as entry 0 of the table that Enemy60_RunSparkAction reads. */
void Enemy60_StepSpark(ActorF2 *o) {
    Vec3 at;
    s32 sc;
    s32 which;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->timer1 = 90;
        o->timer0 = 10;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 0.0f;
        Effect_Spawn54AtOffset(o->mtx, &at);
        Light_SpawnFollowFlash(o, o->pos);
        which = (s8)(random_number(1) & 1);
        sc = gOptions.scenario;
        if (sc == SCENARIO_ELIMINATION_3 || sc == SCENARIO_ELIMINATION_1 || sc == SCENARIO_ELIMINATION_2) {
            request_bank1_sound_no_owner(o->pos, which != 0 ? 0x49 : 0x48);
        } else {
            request_bank1_sound_no_owner(o->pos, which != 0 ? 0x19 : 0x18);
        }
        break;
    case 1:
        if (--o->timer1 <= 0) {
            o->timer1 = 0;
        }
        if (--o->timer0 <= 0) {
            o->act[2]++;
            o->grabAnswer = 0;
            o->contactFlags &= 0xFE;
            if (o->unk5 == 0) {
                Attack_StartFromList(o, 0x6F, 1);
            } else {
                Attack_StartFromList(o, 0xC9, 1);
            }
        }
        break;
    case 2:
        if (--o->timer1 <= 0) {
            o->contactFlags |= 1;
            Enemy60_StartAction(o, 1, 0);
        }
        break;
    }
}
