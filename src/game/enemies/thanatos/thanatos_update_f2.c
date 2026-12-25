// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_update_f2.c */
/* File 2's second Thanatos: one frame of it. */

#include "common.h"
#include "enums/act_thanatos.h"
#include "thanatos_update_f2.h"

/* Runs one frame: its target and how far it is, a hit it takes, the action, its movement, its sounds and its head, and
   what the others are told.
   Runs when Thanatos_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_UpdateScripted(ActorF2 *o) {
    ThanatosTimers *t = (ThanatosTimers *)o;

    o->unkC4A = 1;
    D_0024B298 = o->target;
    if (o->pos[0] == o->prevPos[0] && o->pos[2] == o->prevPos[2]) {
        D_0024B280 = 0;
    } else {
        D_0024B280 = 1;
    }
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x201;
    o->noHitTimer = 0;
    o->noFloor = 0;
    o->unkC9E = 0;
    D_0024B284 = 0;
    o->rootMove[0] = o->rootMove[1] = o->rootMove[2] = 0.0f;
    if (o->unkC9C == 0) {
        *(FourFloats *)o->unkC8C = *D_007350EC[0][1];
        *(FourFloats *)o->sphere = *(FourFloats *)o->unkC8C;
        *(FourFloats *)o->prevSphere = *(FourFloats *)o->sphere;
    }
    if ((D_0024B298 = o->target) != NULL) {
        o->targetDist = Enemy_GetPlayerDistance(o, (s8)D_0024B298->kind);
    }
    if (o->act[0] != THANATOS_ACT_HURT && o->act[0] != 4) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0);
    }
    if (o->act[0] != 0 && o->act[0] != 4 && (u8)o->hitPending != 0) {
        Thanatos_TakeHitB(o);
    }
    Enemy_DecayKnockDown(o);
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    D_0074DA60[o->act[0]](o);
    if (o->unk4 != 0) {
        Enemy_SpawnEffect80OnBody(o);
    }
    if (o->unkC9E == 0) {
        if (D_0024B284 != 0) {
            Actor_MoveByMotionStep(o);
        } else {
            Char_RotatedDisplacement(o);
        }
    } else {
        memset(o->velocity, 0, 12);
    }
    if (t->unkD60 > 0) {
        o->unkD81 = 1;
        t->unkD60--;
    } else {
        o->unkD81 = 0;
        t->unkD60 = 0;
    }
    if (--t->unkD62 <= 0) {
        t->unkD62 = 30;
        request_spatial_actor_sound_bank12(o, 6, 0);
    }
    if (o->unkD68 != 0) {
        if (--o->unkD68 <= 0) {
            o->unkD68 = 0;
        }
    }
    Thanatos_TurnHeadToTarget(o, 1);
    Thanatos_StepRampValue(o);
    Enemy_AddToHittableList(o);
    Scr_StepNodeAnglePair(o);
    Actor_StepCameraSequence(o);
    o->unkBCC = o->unkC54;
    Enemy_SendChangedMessage(o, (s8)o->unkC54);
}
