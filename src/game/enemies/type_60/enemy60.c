/* BOTH GAMES | game > enemies > type 60 > enemy60.c */
/* Enemy type 60. Which creature it is has not been worked out. What the code shows: it stays unseen, cannot be hit,
   waits for a time, then appears with a light, a burst and a sound (File 1's enemy60_steps_f1.c).

   How to read it: act[0] is the enemy's action, act[1] the step of that action. The game calls Enemy60_Update once a
   frame.

   Games: Both games.
   Versions: Japanese. */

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

/* One byte of the enemy's record: when the room's set-up puts a number here, the enemy starts in that step of action 5.
   */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B */
} StartView;

/* Its "where it can be hit" shape: one sphere of radius 0, so nothing can hit it. (The second line, radius -1, ends the
   list.) */
ActorHitSphere D_006FB560[2] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

/* Runs one enemy of type 60 for one frame.

   When the game runs it: once a frame for each enemy of this type.
   In: t, the enemy. Out: nothing; the enemy itself is changed.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_Update(Thing *t) {
    /* Remember where it was and how it was turned. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    /* Start the frame clean: only movement flag 0x10 (not known yet), its motion may move it, nothing to tell the
       others. */
    t->moveFlags = 0x10;
    t->skipRootMotion = 0;
    t->tellOthers = 0;
    Enemy_UpdateTargetRelation(t, t->target); /* how far away its target is and in which direction */
    t->unkC29 = t->posture; /* note its posture for this frame */
    /* Run the function of its action, the one for the action it is in (act[0]), from its list of actions. */
    D_00708460[t->act[0]](t);
    t->enemyFlags |= 0x20B; /* partners ignore it (0x200); flags 1, 2 and 8 are not known yet */
    t->moveFlags |= 0x25; /* for this frame: walls do not stop it, nothing can hit it, it is carried along */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) send what was noted in tellOthers */
}

/* Action 0: sets the enemy up when its room is entered.

   When the game runs it: once, on the enemy's first frame.
   In: t, the enemy. Out: nothing; it is in action 5 (step 1 if it belongs to another room, or the step its set-up
   names) or in action 1, step 0, with that step's wait.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_Init(Thing *t) {
    StartView *v = (StartView *)t; /* the same enemy, seen as its start byte */

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx); /* build its turn from its three angles */
    t->visible = 0; /* not drawn */
    /* Normal size, no motion, no knock-down count, on no route, the usual collision, no shadow, and the hit shape that
       nothing can hit. Its remembered action and its timers are cleared. */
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
    /* Its record says it is in another room than the one loaded: action 5, step 1. */
    if (gOptionsRoom[0] != gEnemySets[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        return;
    }
    /* The room's set-up names a start step: action 5 at that step. */
    if (v->startStep != 0) {
        t->act[0] = 5;
        t->act[1] = v->startStep;
        t->act[2] = 0;
        t->act[3] = 0;
        return;
    }
    /* Otherwise: action 1, step 0, with its wait. */
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy60_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Action 1: runs the step, the one for the step it is in (act[1]), from its list of steps.

   In: t, the enemy. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_Move(Thing *t) {
    D_0023B390[t->act[1]](t);
}

/* Action 1's waiting step: counts the wait down, then starts action 2, step 0.

   What the player sees: nothing yet; the enemy bides its time.
   In: t, the enemy. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_CountDownStep(Thing *t) {
    if (--t->timer1 <= 0) {
        Enemy60_StartAction(t, 2, 0);
    }
}

/* Action 2: runs the step, the one for the step it is in (act[1]), from its list of steps.

   In: t, the enemy. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_RunMainAction(Thing *t) {
    D_0023B398[t->act[1]](t);
}

/* The hidden step: the enemy is not drawn and is out of play.

   In: t, the enemy. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_HideStep(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = 5; /* movement flags: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 9; /* flags 1 and 8 (not known yet) */
}

/* Starts an action at a step, from its first piece.

   In: t, the enemy; act, the action; step, the step.
   Out: nothing; the old action and step are remembered, the new step's wait is set, and (online) the others are told.

   Games: Both games.
   Versions: Japanese. */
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
