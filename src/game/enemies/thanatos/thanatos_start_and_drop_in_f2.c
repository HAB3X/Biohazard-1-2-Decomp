// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_start_and_drop_in_f2.c */
/* Thanatos in File 2: his start, and how he drops into a room. */

#include "common.h"
#include "enums/scenario.h"
#include "thanatos_start_and_drop_in_f2.h"

/* Starts him as his set says: in the room, waiting to drop in, to come in, or hidden.
   File 2 only. */
void Thanatos_StartF2(ActorF2 *o) {
    ThanatosWork *w = (ThanatosWork *)o;

    o->enemyFlags &= ~0x20;
    o->target = gThanatosTarget = (ActorF2 *)&gPlayers[Enemy_FindFirstPlayerInPlay(o)];
    o->unkD3D = 0;
    o->unkD84 = 0;
    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], o->mtx);
    o->visible = 0;
    o->castsShadow = 0;
    w->unkD62 = 1;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    o->timer0 = 60 / gFrameStep * gEnemySetsStartDelay[o->set].v;
    o->timer0 = 180 / gFrameStep;
    o->enemyFlags |= 0x201;
    o->unkBF6 = 0x71C;
    o->unkBF8 = 0x71C;
    w->unkD6A = 1;
    w->stuck = 0;
    switch (o->unkC48) {
    case 0:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        break;
    case 1:
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->timer0 = 10;
        gEnemySets[o->set].pos[0] = 4800;
        gEnemySets[o->set].pos[1] = 0;
        gEnemySets[o->set].pos[2] = 8700;
        break;
    case 2:
        o->act[0] = 9;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        break;
    case 3:
        o->act[0] = 9;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        break;
    case 4:
        Thanatos_Hide(o);
        break;
    default:
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        o->visible = 1;
        o->castsShadow = 1;
        break;
    }
    Thanatos_SetMotion((Thing *)o, 0, 0, 0.0f, 0.0f);
    o->moveScale = 1.0f;
    o->unkC9C = 0;
    o->motion = -1;
    o->unkC4C = 0;
    o->unkD83 = 0;
    o->unkCB6 = o->unkCB7 = 0;
    o->targetIndex = 0;
    o->maxHp = o->hp;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < ((AnimsPer *)o->anims)->per; gSharedLoopCounter++) {
        ((Thing *)o)->layers[gSharedLoopCounter].unk10[0xB] = 0;
    }
    w->unkD49 = 8;
    w->unkD5B = 12;
    o->shadowDef = D_00707D70[0];
    o->hitShape = D_24A320[0];
    *(FourFloats *)o->unkC8C = *D_007350EC[0][0];
    *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
    *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    o->collMask = 0x20FFFF;
    o->collMask2 = 0;
    o->unk54D = 16;
    o->lookBone = 22;
    o->unkCA0 = 1;
}

/* Waits, leaps down into the room, lands and begins to choose what to do; the door's flag is set as he comes.
   File 2 only. */
void Thanatos_StepDropIn(ActorF2 *o) {
    ThanatosWork *w = (ThanatosWork *)o;
    Mat44 turn;
    Vec3 out;
    f32 ahead[3];

    Enemy_SendScenarioMessageOnce(o, 0);
    o->moveFlags = 0xF;
    o->noHitTimer = 0xFF;
    switch (o->act[2]) {
    case 0:
        if (gEventFlags[4] & 0x80000000) {
            o->timer0 = 1;
        }
        if (--o->timer0 <= 0) {
            o->act[2]++;
            o->visible = 1;
            o->castsShadow = 1;
            Thanatos_SetMotion((Thing *)o, 17, 0, 0.0f, 0.0f);
            Actor_ClearTrackRestartMarks(o);
            o->unkC48 = 0;
            gEnemySetsReleased[o->set].v = 1;
            EvFlag_PutAsOurs(0x9F, 1);
            o->timer0 = 50 / gFrameStep;
            o->unkC60[0] = 4800.0f;
            o->unkC60[1] = 0.0f;
            o->unkC60[2] = 8700;
            o->unkC54 = 0x1E;
        }
        break;
    case 1:
        if (--o->timer0 <= 0) {
            o->act[2]++;
            o->act[3] = 1;
            o->timer1 = 6 / gFrameStep;
        }
        break;
    case 2:
        o->act[2] = 3;
        ahead[0] = 0.0f;
        ahead[1] = 0.0f;
        ahead[2] = 50.0f;
        Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (f32 *)&turn);
        flvecApplyMat33(&out, ahead, &turn);
        w->leap = out;
        w->leap.y = 40.0f;
        w->pull.x = 0.0f;
        w->pull.y = -4.0f;
        w->pull.z = 2.5f;
        ahead[0] = 0.0f;
        ahead[1] = 0.0f;
        ahead[2] = D_00707B70;
        Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (f32 *)&turn);
        flvecApplyMat33(&out, ahead, &turn);
        w->leap = out;
        w->leap.y = D_00707B74;
        w->pull.y = D_00707B78;
        w->pull.z = D_00707B7C;
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        o->noFloor = 1;
        o->moveFlags = 1;
        o->pos[1] += w->leap.y;
        w->leap.y += w->pull.y;
        o->pos[0] += w->leap.x;
        w->leap.x += w->pull.x;
        o->pos[2] += w->leap.z;
        w->leap.z += w->pull.z;
        if (w->leap.y < 0.0f) {
            o->act[2]++;
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        o->noFloor = 1;
        o->moveFlags = 1;
        o->pos[1] += w->leap.y;
        w->leap.y += w->pull.y;
        o->pos[2] += w->leap.z;
        if (o->pos[1] < o->floorY) {
            o->act[2]++;
            o->pos[1] = o->floorY;
            Thanatos_SetMotion((Thing *)o, 15, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(o);
        }
        break;
    case 5:
        o->act[2]++;
        Effect_SpawnWithCounter(0x81, (Mat44 *)o->mtx, 0, 0);
    case 6:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f)) {
            o->act[2]++;
            o->timer0 = 20 / gFrameStep;
        }
        break;
    case 7:
        if (--o->timer0 <= 0) {
            Enemy_ForgetTargets(o);
            Thanatos_ChooseNext(o);
        }
        break;
    }
    switch (o->act[3]) {
    case 0:
        break;
    case 1:
        if (--o->timer1 <= 0) {
            o->act[3]++;
            o->timer1 = 30 / gFrameStep;
            EvFlag_PutAsOurs(0x42, 1);
        }
        break;
    case 2:
        if (--o->timer1 <= 0) {
            o->act[3]++;
            if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3) {
                PlayerFlag_Put(0x50, 1, 0);
            }
        }
        break;
    }
}
