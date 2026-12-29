// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_attack_and_chase_f2.c */
/* File 2's enemy type 41 and the one like it (B): one frame, chasing, wandering, attacking. */

#include "common.h"
#include "enemy_type_41_attack_and_chase_f2.h"

/* Runs one frame: its target and how far it is, a hit it takes, the action, its movement and its head, and what the
   others are told.
   Runs when Enemy41_UpdateB calls it. */
void Enemy41_Update(ActorF2 *o) {
    if (o->room != gEnemySets[o->set].room) {
        o->act[0] = 9;
    }
    gEnemy41Target = o->target;
    if (o->pos[0] == o->prevPos[0] && o->pos[2] == o->prevPos[2]) {
        D_0024B2AC = 0;
    } else {
        D_0024B2AC = 1;
    }
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->visible = 1;
    o->castsShadow = 1;
    o->moveFlags = 0x10;
    o->tellOthers = 0;
    o->unkC55 = 1;
    o->enemyFlags &= ~1;
    o->noHitTimer = 0;
    o->noFloor = 0;
    D_0024B2B0 = 0;
    o->skipRootMotion = 0;
    o->toldOthers = 1;
    o->rootMove[0] = o->rootMove[1] = o->rootMove[2] = 0.0f;
    if (o->act[0] != 4 && (gEventFlags[2] & 0x200000) && !(gEventFlags[18] & 0x200000)) {
        o->hitPending = 1;
        o->damage = o->hp + 1;
    }
    if ((gEnemy41Target = o->target) != NULL) {
        o->targetDist = Enemy_GetPlayerDistance(o, (s8)gEnemy41Target->kind);
    }
    if (o->act[0] != 3 && o->act[0] != 4) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->sightRange, o->sightAngle, o->senseRange, 0);
    }
    if (o->act[0] != 4 && o->act[0] != 9 && o->visible == 1) {
        Enemy_SpawnEffect80OnBody(o);
        if ((u8)o->hitPending != 0) {
            Enemy41_TakeHit(o);
        }
    }
    if (o->act[0] != 3) {
        Enemy_DecayKnockDown(o);
    }
    if (o->act[0] != 0) {
        Enemy_SendScenarioMessageOnce(o, 0);
    }
    D_0074FF30[o->act[0]](o);
    if (o->skipRootMotion == 0) {
        if (D_0024B2B0 != 0) {
            Actor_MoveByMotionStep(o);
        } else {
            Char_RotatedDisplacement(o);
        }
    } else {
        memset(o->velocity, 0, 12);
    }
    Enemy41_TurnHeadToTarget(o, 0);
    Enemy_AddToPushList(o);
    Enemy41_ApplyBoneAngles(o);
    switch (o->unkC55) {
    case 1:
        gWorldState.flagBanks[0][3] |= 0x40;
        gWorldState.flagBanks[0][3] &= ~0x80;
        break;
    case 0xFF:
        gWorldState.flagBanks[0][3] &= ~0x40;
        gWorldState.flagBanks[0][3] |= 0x80;
        break;
    }
    o->params[8] = o->tellOthers;
    Enemy_SendChangedMessage(o, (s8)o->tellOthers);
}

/* Chases its target, by the nav points when something is between them, until it is close enough for an attack or has
   lost it.
   Runs as entry 1 of the table that Enemy_RunWithTarget reads. */
void Enemy41_StepChase(ActorF2 *o) {
    ChasingEnemy *c = (ChasingEnemy *)o;

    switch (o->act[2]) {
    case 0xFF:
        o->tellOthers = 64;
    case 0:
        o->act[2] = 1;
        c->unkD66 = 0;
        c->frames = 0;
        if (D_0071A110[0] != o->motionId) {
            Enemy41_StartMotion((Thing *)o, 0x12, 0, 0.0f, 10.0f);
        }
        o->contactFlags = 0;
        Attack_StartFromList(o, 0xA7, 1);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeedsColumn1[o->speedRow].speed);
        if (Enemy41_IsRunHere(o) != 0 && c->frames >= 10 &&
            ((u8)Enemy_PickTarget(o, 250) == 0 || o->targetDist <= 100.0f ||
             (s8)Enemy_IsInView((Actor *)o, o->goalPos, 0x9C68) == 0)) {
            o->act[1] = 2;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        if (Enemy41_IsRunHere(o) != 0 && Enemy_NoticesIfRunHere((Thing *)o, gEnemy41Target, 0x8000, 14, 200.0f)) {
            o->contactFlags |= 1;
            Enemy41_PickCloseAttack(o);
            return;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->contactFlags |= 1;
            Enemy41_StartMotion((Thing *)o, 0x1B, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(o);
        }
        return;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            Enemy41_ChooseNext(o);
        }
        return;
    }
    if (Actor_IsLineBlocked(o, gEnemy41Target)) {
        D_0024B2BC = o->goalPos[0] - o->pos[0];
        D_0024B2B8 = o->goalPos[2] - o->pos[2];
        D_0024B2B4 = Math_SafeSqrt(D_0024B2BC * D_0024B2BC + D_0024B2B8 * D_0024B2B8);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                D_0024B2B4 = 0.0f;
            }
        } else {
            D_0024B2B4 = 0.0f;
        }
        if (D_0024B2B4 <= 40.0f) {
            o->node = o->nextNode;
            o->nextNode = Nav_NextPoint(o->goalPos, gEnemy41Target->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    } else {
        o->unkD6E = 0;
        o->goalPos[0] = gEnemy41Target->pos[0];
        o->goalPos[2] = gEnemy41Target->pos[2];
    }
    o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->goalPos, o->turnSpeed2 * 2, 0xE38, 0);
    c->frames++;
}

/* As Enemy41_StepChase, for the other one.
   Runs as entries 1 and 2 of the table that Enemy41_RunAction6 reads. */
void Enemy41_StepChaseB(ActorF2 *o) {
    ChasingEnemy *c = (ChasingEnemy *)o;

    switch (o->act[2]) {
    case 0xFF:
        o->tellOthers = 64;
    case 0:
        o->act[2] = 1;
        c->unkD66 = 0;
        c->frames = 0;
        if (D_0071A140[0] != o->motionId) {
            Enemy41_StartMotionB((Thing *)o, 0x1A, 0, 0.0f, 10.0f);
        }
        request_spatial_actor_sound_bank12(o, 0x33, 0);
        break;
    case 1:
        if (Enemy_IsRunByThisMachine(o) != 0 && c->frames >= 10 &&
            ((u8)Enemy_PickTarget(o, 250) == 0 || (s8)Enemy_IsInView((Actor *)o, o->goalPos, 0x9C68) == 0)) {
            o->act[2] = 2;
            o->contactFlags |= 1;
            Enemy41_StartMotionB((Thing *)o, 0x1B, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(o);
            return;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeeds[o->speedRow].speed);
        if (Player_OwnsActorRoom(o) != 0 && Enemy_NoticesIfRunHere((Thing *)o, gEnemy41TargetB, 0x4718, 14, 100.0f)) {
            o->act[0] = 2;
            o->act[1] = 5;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            Enemy_ResetShapesAndDecide(o);
        }
        return;
    }
    if (Actor_IsLineBlockedB(o, gEnemy41TargetB)) {
        D_0024B2E4 = o->goalPos[0] - o->pos[0];
        D_0024B2E0 = o->goalPos[2] - o->pos[2];
        D_0024B2DC = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
        if (o->unkD6E != 0) {
            if (--o->timer1 <= 0) {
                D_0024B2DC = 0.0f;
            }
        } else {
            D_0024B2DC = 0.0f;
        }
        if (D_0024B2DC <= 40.0f) {
            o->node = o->nextNode;
            o->nextNode = Nav_NextPoint(o->goalPos, gEnemy41TargetB->pos, o->pos);
            o->timer1 = 600 / gFrameStep;
        }
        o->unkD6E = 1;
    } else {
        o->unkD6E = 0;
        o->goalPos[0] = gEnemy41TargetB->pos[0];
        o->goalPos[2] = gEnemy41TargetB->pos[2];
    }
    o->rot[1] += Enemy_TurnTowardPosF2((Thing *)o, o->goalPos, o->turnSpeed2, 0x6AA4, 1);
    if (Enemy41_ShouldDropTargetB(o) != 0 && o->targetDist < 100.0f &&
        Enemy_IsInView((Actor *)o, gEnemy41TargetB->pos, 0x5550) != 0) {
        Enemy_ResetShapesAndDecide(o);
        return;
    }
    c->frames++;
}

/* Plays an attack, turning to its target from a set frame on; one of them is a leap, one ends turned round.
   Runs as entries 0, 1, 2, 3 and 4 of the table that Enemy41_RunAttackAction reads. */
void Enemy41_StepAttack(ActorF2 *o) {
    LeapingEnemy *l = (LeapingEnemy *)o;

    switch (o->act[2]) {
    case 0xFF:
    case 0:
        Enemy41_StartMotion((Thing *)o, o->act[1] + 0x13, 0, 0.0f, 10.0f);
        Actor_ClearTrackRestartMarks(o);
        if (o->act[2] == 0xFF) {
            o->tellOthers = 60;
        }
        o->act[2] = 1;
        o->contactFlags |= 1;
        l->push = 6.0f;
        ((ActorAltF2 *)o)->accel[2] = D_002492C4;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeedsColumn2[o->speedRow].speed)) {
            if (o->act[1] == 3) {
                o->act[2]++;
                o->timer0 = 2 / gFrameStep;
                o->rot[1] ^= 0x8000;
                Enemy41_StartMotion((Thing *)o, 0, 0, 0.0f, 0.0f);
            } else {
                Enemy41_ChooseNext(o);
            }
        }
        if (o->act[1] == 4 && !(l->push <= 0.0f)) {
            o->rootMove[2] += l->push;
            l->push += ((ActorAltF2 *)o)->accel[2];
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeedsColumn2[o->speedRow].speed);
        if (--o->timer0 <= 0) {
            Enemy41_ChooseNext(o);
        }
        break;
    }
    if (gEnemy41Target != NULL) {
        switch (o->act[3]) {
        case 0:
            if (!(o->motionFrame < (f32)D_24A588[o->act[1]])) {
                if (Enemy_IsInView((Actor *)o, gEnemy41Target->pos, 0x1554) == 0) {
                    o->act[3] = 1;
                    Enemy41_SetTurnToPoint(o, gEnemy41Target->pos, D_0074FFF0[o->act[1]]);
                } else {
                    o->act[3] = 99;
                }
            }
            break;
        case 1:
            if (Enemy_IsInView((Actor *)o, gEnemy41Target->pos, D_0074FFE0[o->act[1]]) != 0) {
                o->act[3]++;
            } else if (Motion_IsInHitWindow(o) != 0) {
                o->rot[1] += o->unk9A;
            }
            break;
        }
    }
}

/* As Enemy41_StepAttack, for the other one, without the leap.
   Runs as entries 0, 1, 2, 3 and 4 of the table that Enemy41_RunAttackActionB reads. */
void Enemy41_StepAttackB(ActorF2 *o) {
    ActorAltF2 *a = (ActorAltF2 *)o;

    switch (o->act[2]) {
    case 0xFF:
    case 0:
        o->act[3] = 0;
        Enemy41_StartMotionB((Thing *)o, o->act[1] + 0xC, 0, 0.0f, 10.0f);
        if (o->act[2] == 0xFF) {
            o->tellOthers = 60;
        }
        o->act[2] = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeedsColumn2[o->speedRow].speed)) {
            a->unkD60_half = 0;
            switch (o->act[1]) {
            case 1:
            case 2:
                a->unkD60_half = 40 / gFrameStep;
            default:
                Enemy_ResetShapesAndDecide(o);
                break;
            case 4:
                o->act[2]++;
                o->timer0 = 2 / gFrameStep;
                o->rot[1] ^= 0x8000;
                Enemy41_StartMotionB((Thing *)o, 0, 0, 0.0f, 0.0f);
                break;
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, gEnemySpeedsColumn2[o->speedRow].speed);
        if (--o->timer0 <= 0) {
            Enemy_ResetShapesAndDecide(o);
        }
        break;
    }
    if (gEnemy41TargetB != NULL) {
        switch (o->act[3]) {
        case 0:
            if (!(o->motionFrame < (f32)D_24A5C0[o->act[1]])) {
                if (Enemy_IsInView((Actor *)o, gEnemy41TargetB->pos, 0x1554) == 0) {
                    o->act[3] = 1;
                    Enemy41_SetTurnToPointB(o, gEnemy41TargetB->pos, D_007501E0[o->act[1]]);
                } else {
                    o->act[3] = 99;
                }
            }
            break;
        case 1:
            if (Enemy_IsInView((Actor *)o, gEnemy41TargetB->pos, D_007501D0[o->act[1]]) != 0) {
                o->act[3]++;
            } else if (Enemy_AttackIsActive(o) != 0) {
                o->rot[1] += o->unk9A;
            }
            break;
        }
    }
}
