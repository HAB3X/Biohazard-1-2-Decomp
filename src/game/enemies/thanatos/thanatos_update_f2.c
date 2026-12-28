// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_update_f2.c */
/* The frame update of a Thanatos that a room script drives, in File 2. The File 1 twin is in thanatos_f1.c, whose
   opening explains his actions. */

#include "common.h"
#include "enums/act_thanatos.h"
#include "thanatos_update_f2.h"

/* Runs one frame of a Thanatos that a room script drives (one with a variant number; Thanatos_Update calls this for
   him): it saves where he was, measures how far his target is, answers a hit, runs his action, moves him, plays his
   sound every 30 frames, turns his head and tells the other players what changed.
   File 2 also marks toldOthers, notes whether his first countdown (unkD48) still runs, and sends tellOthers itself.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_UpdateScripted(Thing *t) {
    t->toldOthers = 1;
    D_0024B298 = t->target;
    if (t->pos[0] == t->prevPos[0] && t->pos[2] == t->prevPos[2]) {
        gThanatosMoved = 0;
    } else {
        gThanatosMoved = 1;
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ShortVec4 *)t->prevRot = *(ShortVec4 *)t->rot;
    t->moveFlags = 0x10;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    t->noHitTimer = 0;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    gThanatosUseMotionStep = 0;
    t->rootMove[0] = t->rootMove[1] = t->rootMove[2] = 0.0f;
    if ((s8)t->unkC80 == 0) {
        *(FourFloats *)&t->postureQuat = *D_007350EC[0][1];
        *(FourFloats *)t->sphere = *(FourFloats *)&t->postureQuat;
        *(FourFloats *)t->prevSphere = *(FourFloats *)t->sphere;
    }
    /* match: the target is stored a second time; testing the first copy drops one instruction. */
    if ((D_0024B298 = t->target) != NULL) {
        t->targetDist = Enemy_GetPlayerDistance(t, D_0024B298->kind);
    }
    if (t->act[0] != THANATOS_ACT_HURT && t->act[0] != THANATOS_ACT_SLIDE_TO_SAVED_SPOT) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    }
    if (t->act[0] != THANATOS_ACT_SET_UP && t->act[0] != THANATOS_ACT_SLIDE_TO_SAVED_SPOT && t->hitPending != 0) {
        Thanatos_TakeHitB(t);
    }
    Enemy_DecayKnockDown(t);
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    D_0074DA60[t->act[0]](t);
    if (t->unk_4 != 0) {
        Enemy_SpawnEffect80OnBody(t);
    }
    if (t->skipRootMotion == 0) {
        if (gThanatosUseMotionStep != 0) {
            Actor_MoveByMotionStep(t);
        } else {
            Char_RotatedDisplacement(t);
        }
    } else {
        memset(t->vel, 0, 12);
    }
    if (t->unkD48 > 0) {
        t->unkD65 = 1;
        t->unkD48--;
    } else {
        t->unkD65 = 0;
        t->unkD48 = 0;
    }
    if (--t->unk_D4A <= 0) {
        t->unk_D4A = 30;
        request_spatial_actor_sound_bank12(t, 6, 0);
    }
    if (t->unk_D50 != 0) {
        if (--t->unk_D50 <= 0) {
            t->unk_D50 = 0;
        }
    }
    Thanatos_TurnHeadToTarget(t, 1);
    Thanatos_StepRampValue(t);
    Enemy_AddToHittableList(t);
    Scr_StepNodeAnglePair(t);
    Actor_StepCameraSequence(t);
    /* match: read as an unsigned byte here; as the signed member the load is lb, not the original's lbu. */
    t->params[8] = *(u8 *)&t->tellOthers;
    Enemy_SendChangedMessage(t, t->tellOthers);
}
