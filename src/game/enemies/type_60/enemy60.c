/* BOTH GAMES | game > enemies > type 60 > enemy60.c */
/* Enemy type 60, not identified. */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "script.h"
#include "actor_hit_sphere.h"
#include "capcom/objhead.h"
#include "collection_f2.h"
#include "scissortail.h"
#include "game_enemies_type_60_decls.h"
#include "actord.h"



void Enemy_UpdateTargetRelation(Thing *t, ActorHead *target);

/* The room's start state of an actor: a nonzero byte selects the first step directly. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B */
} StartView;

/* The initial sphere has zero radius. */
ActorHitSphere D_006FB560[2] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

/* Saves the actor's previous pose, updates its target relation and runs the handler for its action.
   Both games. */
void Enemy60_Update(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->skipRootMotion = 0;
    t->tellOthers = 0;
    Enemy_UpdateTargetRelation(t, t->target);
    t->unkC29 = t->posture;
    D_00708460[t->act[0]](t);
    t->enemyFlags |= 0x20B;
    t->moveFlags |= 0x25; /* for this frame: walls do not stop it, nothing can hit it, it is carried along */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Sets up an enemy when its room is entered: rebuilds its matrix, clears the shape and motion fields
   and enters the state the room's scenario selects.
   Both games. */
void Enemy60_Init(Thing *t) {
    StartView *v = (StartView *)t;

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 0; /* not drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->shadowDef = 0;
    t->hitShape = D_006FB560;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (gOptionsRoom[0] != gEnemySets[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        return;
    }
    if (v->startStep != 0) {
        t->act[0] = 5;
        t->act[1] = v->startStep;
        t->act[2] = 0;
        t->act[3] = 0;
        return;
    }
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy60_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Runs the handler for the actor's current substate.
   Both games. */
void Enemy60_Move(Thing *t) {
    D_0023B390[t->act[1]](t);
}

/* Counts the actor's timer down and, when it runs out, enters its next state.
   Both games. */
void Enemy60_CountDownStep(Thing *t) {
    if (--t->timer1 <= 0) {
        Enemy60_StartAction(t, 2, 0);
    }
}

/* Runs the handler for the actor's current substate.
   Both games. */
void Enemy60_RunMainAction(Thing *t) {
    D_0023B398[t->act[1]](t);
}

/* Hides the actor and sets the flags that keep it out of play.
   Both games. */
void Enemy60_HideStep(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 9;
}

/* Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36
   1).
   Both games. */
void Enemy60_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy60_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
