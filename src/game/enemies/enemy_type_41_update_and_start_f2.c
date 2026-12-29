// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_41_update_and_start_f2.c */
/* File 2's enemy type 41: how both kinds start, and the update of the second. */

#include "common.h"
#include "enums/scenario.h"
#include "enemy_type_41_update_and_start_f2.h"
#include "scenario_is_showdown.h"

/* Updates the second kind once a frame: its target and how far it is, a hit, its action, then how it moves and turns
   its head. It dies when a flag of the scenario says so.
   Runs as entry 26 of the table that Placement_CreateRoomEnemies reads. */
void Enemy41_UpdateB(ActorF2 *o) {
    Enemy41Counters *w = (Enemy41Counters *)o;

    if (o->def == 1 || o->def == 3) {
        Enemy41_Update(o);
        return;
    }
    if (o->room != gEnemySets[o->set].room) {
        o->act[0] = 9;
    }
    if (o->pos[0] == o->prevPos[0] && o->pos[2] == o->prevPos[2]) {
        D_0024B2D4 = 0;
    } else {
        D_0024B2D4 = 1;
    }
    o->visible = 1;
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->tellOthers = 0;
    o->unkC55 = 1;
    o->unkC56++;
    o->enemyFlags &= ~0x201;
    o->noHitTimer = 0;
    o->noFloor = 0;
    D_0024B2D8 = 0;
    o->skipRootMotion = 0;
    o->toldOthers = 1;
    o->rootMove[0] = o->rootMove[1] = o->rootMove[2] = 0.0f;
    if (o->act[0] != 4 && !Scenario_IsShowdown() && (gEventFlags[2] & 0x200000) && !(gEventFlags[18] & 0x200000)) {
        o->hitPending = 1;
        o->damage = o->hp + 1;
    }
    if ((gEnemy41TargetB = o->target) != NULL) {
        if (gEnemy41TargetB != NULL && gEnemy41TargetB->active != 0 && gEnemy41TargetB->visible == 1) {
            switch (gEnemy41TargetB->type) {
            case 0:
                o->targetDist = Enemy_GetPlayerDistance(o, (s8)gEnemy41TargetB->kind);
                break;
            case 2:
                D_0024B2E4 = o->pos[0] - gEnemy41TargetB->pos[0];
                D_0024B2E0 = o->pos[2] - gEnemy41TargetB->pos[2];
                o->targetDist = Math_SafeSqrt(D_0024B2E4 * D_0024B2E4 + D_0024B2E0 * D_0024B2E0);
                break;
            }
        } else {
            o->target = NULL;
        }
    }
    if (o->act[0] != 3 && o->act[0] != 4) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->sightRange, o->sightAngle, o->senseRange, 0);
    }
    if (o->act[0] != 4 && (u8)o->hitPending != 0) {
        Enemy41_TakeHitB(o);
    }
    if (o->act[0] != 3) {
        Enemy_DecayKnockDown(o);
    }
    if (o->act[0] != 0) {
        Enemy_SendScenarioMessageOnce(o, 0);
    }
    D_00750110[o->act[0]](o);
    if (o->skipRootMotion == 0) {
        if (D_0024B2D8 != 0) {
            Actor_MoveByMotionStep(o);
        } else {
            Char_RotatedDisplacement(o);
        }
    } else {
        memset(o->velocity, 0, 12);
    }
    Enemy41_TurnHeadToTargetB(o, 0);
    if (w->unkD60 != 0) {
        w->unkD60--;
    }
    Enemy_AddToPushList(o);
    Enemy41_ApplyBoneAnglesB(o);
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
    if (w->unkBBC == 5 || w->unkBBC == 3) {
        o->enemyFlags |= 0x201;
    }
    o->params[8] = o->tellOthers;
    Enemy_SendChangedMessage(o, (s8)o->tellOthers);
}

/* Starts the first kind as its set says: standing, hidden, waiting to come in, or dead where it died.
   Runs as entry 0 of the table that Enemy41_RunSetUpAction reads. */
void Enemy41_Start(ActorF2 *o) {
    Enemy41AtStart *b = (Enemy41AtStart *)o;

    o->target = gEnemy41Target = (ActorF2 *)&gPlayers[Enemy_FindFirstPlayerInPlay((Thing *)o)];
    o->unkD3D = 0;
    o->enemyFlags = 0;
    o->unkC55 = 0;
    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    memset(&o->prevAct[0], 0, 4);
    memset(&o->timer0, 0, 8);
    if (o->hp <= 0 && gOptions.room == gEnemySets[o->set].room) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 2;
        o->act[3] = 0;
        o->moveFlags |= 4;
        o->noHitTimer = 0xFF;
        o->contactFlags |= 1;
        o->enemyFlags |= 0x201;
        Enemy41_StartMotion((Thing *)o, 10, 0, 328.0f, 10.0f);
        Actor_ClearTrackRestartMarks(o);
        return;
    }
    switch (o->hiddenStep) {
    case 1:
        o->act[0] = 8;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 1;
        o->castsShadow = 1;
        Enemy41_StartMotion((Thing *)o, 0, 0, 0.0f, 0.0f);
        break;
    case 2:
        o->act[0] = 9;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 3:
        o->act[0] = 11;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 4:
        o->act[0] = 11;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / gFrameStep;
        Enemy41_StartMotion((Thing *)o, 0, 0, 0.0f, 0.0f);
        break;
    case 0:
    default:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->unkC55 = 1;
        Enemy41_StartMotion((Thing *)o, 0, 0, 0.0f, 0.0f);
        break;
    }
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->knockDown = 0;
    b->unkD6D = 0;
    o->nextNode = 0;
    o->node = 0;
    o->targetIndex = 0;
    o->maxHp = o->hp;
    for (gEnemy41Loop = 0; gEnemy41Loop < ((u8 *)o->anims)[1]; gEnemy41Loop++) {
        b->tracks[gEnemy41Loop].restart = 0;
    }
    o->unkD3D = 8;
    o->unkD4F = 12;
    o->shadowDef = D_00719FB0[o->def];
    o->hitShape = f2_D_0071A060[o->def];
    *(BodySphere *)o->bodySphere = *D_007350E4[0][o->def];
    *(BodySphere *)o->sphere = *(BodySphere *)o->bodySphere;
    *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 14;
    o->lookBone = 14;
    o->turnSpeed = o->turnSpeed2 = 0x960;
}

/* Enemy41_Start for the second kind; two of its variants begin without a target.
   Runs as entry 0 of the table that Enemy41_RunSetUpActionB reads. */
void Enemy41_StartB(ActorF2 *o) {
    Enemy41AtStart *b = (Enemy41AtStart *)o;
    u8 n;

    o->params[9] = 5;
    n = Enemy_FindFirstPlayerInPlay((Thing *)o);
    if (b->targetChoice != 3 && b->targetChoice != 5) {
        o->target = gEnemy41TargetB = (ActorF2 *)&gPlayers[n];
    } else {
        o->target = gEnemy41TargetB = NULL;
    }
    o->unkD3D = 0;
    o->enemyFlags = 0;
    o->unkC55 = 0;
    o->turnSpeed = 0x5B0;
    o->turnSpeed2 = 0xB60;
    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    memset(&o->prevAct[0], 0, 4);
    memset(&o->timer0, 0, 8);
    o->visible = 1;
    o->castsShadow = 1;
    if (o->hp <= 0 && gOptions.room == gEnemySets[o->set].room) {
        o->visible = 1;
        o->castsShadow = 1;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 2;
        o->act[3] = 0;
        o->moveFlags |= 4;
        o->noHitTimer = 0xFF;
        o->contactFlags |= 1;
        o->enemyFlags |= 0x201;
        Enemy41_StartMotionB((Thing *)o, 10, 0, 328.0f, 10.0f);
        Actor_ClearTrackRestartMarks(o);
        return;
    }
    b->unkD60 = 0;
    b->pace = D_007501C0[o->unk5];
    switch (o->hiddenStep) {
    case 1:
        o->act[0] = 8;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 2:
        o->act[0] = 9;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 3:
        o->act[0] = 11;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->visible = 0;
        o->castsShadow = 0;
        break;
    case 4:
        o->act[0] = 11;
        o->act[1] = 0;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / gFrameStep;
        break;
    case 5:
        o->act[0] = 11;
        o->act[1] = 1;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / gFrameStep;
        break;
    default:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        break;
    }
    Enemy41_StartMotionB((Thing *)o, 0, 0, 0.0f, 0.0f);
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->knockDown = 0;
    b->unkD6D = 0;
    o->nextNode = 0;
    o->node = 0;
    o->targetIndex = 0;
    o->maxHp = o->hp;
    for (D_0024B2F8 = 0; D_0024B2F8 < ((u8 *)o->anims)[1]; D_0024B2F8++) {
        b->tracks[D_0024B2F8].restart = 0;
    }
    o->unkD3D = 8;
    o->unkD4F = 12;
    o->shadowDef = D_00719FB0[o->def];
    o->hitShape = f2_D_0071A060[o->def];
    *(BodySphere *)o->bodySphere = *D_007350E4[0][o->def];
    *(BodySphere *)o->sphere = *(BodySphere *)o->bodySphere;
    *(BodySphere *)o->prevSphere = *(BodySphere *)o->sphere;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 14;
    o->lookBone = 14;
}
