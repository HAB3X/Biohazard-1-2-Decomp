/* BOTH GAMES | game > enemies > severed arms > severed_arms_update.c */
/* GAME.BIN: a script flag test, the waiting and idle steps of several enemy kinds and how they pick a target. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "actord.h"
#include "gamedecl.h"
#include "knockback.h"
#include "enemy_ai.h"
#include "collection_f2.h"
#include "severed_arms.h"
#include "game_enemies_severed_arms_decls.h"
#include "enums/act_severed_arms.h"

/* The room's start state of an actor: a nonzero byte selects the first step directly. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B */
} StartView;


void SeveredArms_SetStepTimers(Thing *t);

/* Runs the severed arms for one frame: they answer a hit, run their action, move by their motion and tell the other
   players when their action changed.
   Both games. */
void SeveredArms_Update(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Enemy_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending && SeveredArms_TakeHit(t, 0)) {
        SeveredArms_SetStepTimers(t);
        Enemy_SendChangedMessage(t, 2);
    }
    t->unkC29 = t->posture;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->enemyFlags &= ~8;
    D_006FFED0[t->act[0]](t);
    t->moveFlags |= 0x25; /* for this frame: walls do not stop it, nothing can hit it, it is carried along */
    t->noFloor = 1; /* it is not put on the floor */
    if (!t->skipRootMotion) {
        Char_RotatedDisplacement((DrawObjFull *)t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006FFEE8, (Knock *)t->unkD1C);
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Sets up an enemy when its room is entered: rebuilds its matrix, clears its fields and enters the
   state its record and the room's scenario select.
   Both games. */
void SeveredArms_Init(Thing *t) {
    StartView *sv = (StartView *)t;
    u8 set;
    s32 start;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->shadowDef = 0;
    t->hitShape = D_0023B268;
    t->unk551 = 0;
    t->lookBone = 0;
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    set = t->set;
    if (gOptionsRoom[0] != gEnemySets[set].room) {
        t->act[0] = SEVERED_ARMS_ACT_RESET;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        return;
    }
    if (gEnemySets[set].dead & 3) {
        SeveredArms_SetMotion(t, D_0023BFD8[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 0;
        t->act[3] = 0;
        t->hp = 0; /* no health left */
        t->visible = 0; /* not drawn */
    } else {
        start = sv->startStep;
        if (start != 0) {
            SeveredArms_SetMotion(t, D_0023BFDC[start & 0xFF]);
            t->act[0] = SEVERED_ARMS_ACT_RESET;
            t->act[1] = sv->startStep;
            t->act[2] = 0;
            t->act[3] = 0;
            t->visible = 0; /* not drawn */
            return;
        }
        SeveredArms_SetMotion(t, 0);
        t->posture = 0;
        t->act[0] = SEVERED_ARMS_ACT_RUN_WAIT_ACTION;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        SeveredArms_SetStepTimers(t);
    }
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
