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
#include "enemy60_decls.h"

void Enemy_UpdateTargetRelation(Thing *t, ActorHead *target);

/* One byte of the enemy's record: when the room's set-up puts a number here, the enemy starts in that step of action 5.
   */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B */
} StartView;

/* Its "where it can be hit" shape: one sphere of radius 0, so nothing can hit it. (The second line, radius -1, ends the
   list.) */
ActorHitSphere gEnemy60HitShape[2] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

/* Runs one enemy of type 60 for one frame. Which creature or trap type 60 is has not been worked out: it is never
   drawn and nothing can hit it; what the player sees is its appearing (Enemy60_AppearStep: a light, a burst and a
   sound, and a short time when touching it hurts).

    Runs every frame for each enemy of this type, from the enemy update table.
   In: t, the enemy. Out: nothing; the enemy itself is changed.

   Its actions (gEnemy60Actions): 0 set up, 1 wait, 2 appear, 3 and 4 empty, 5 hidden.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_Update(Thing *t) {
    /* Remember where it was and how it was turned. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    /* Start the frame clean: only movement flag 0x10 (not known yet), its motion may move it, nothing to tell the
       others. */
    t->moveFlags = 0x10; /* this frame's move marks start afresh: only 0x10 (not known yet) */
    t->skipRootMotion = 0;
    t->tellOthers = 0;
    Enemy_UpdateTargetRelation(t, t->target); /* how far away its target is and in which direction */
    /* keep a copy (unkC29) of how it is lined up (posture: 0 on the floor; 1, 2, 3 on walls and ceilings); what
       reads the copy has not been checked */
    t->unkC29 = t->posture;
    /* Run the function of its action (act[0]) from its list of actions. */
    gEnemy60Actions[t->act[0]](t);
    t->enemyFlags |= 0x20B; /* players' aim skips it (1) and partners too (0x200); what 2 and 8 do is not known yet */
    t->moveFlags |= 0x25; /* for this frame: walls do not stop it, nothing can hit it, it is carried along */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    Enemy_SendChangedMessage(t, t->tellOthers); /* (online) tell the other players what changed this frame */
}

/* Action 0: sets the enemy up when its room is entered.

   What the player sees: nothing; the enemy is not drawn.
    Runs once, on the enemy's first frame (action 0 of gEnemy60Actions).
   In: t, the enemy. Out: nothing; it is hidden in action 5 (step 1 if it belongs to another room, or the step its
   set-up names) or waits in action 1, step 0, with that step's wait.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_Init(Thing *t) {
    StartView *v = (StartView *)t; /* the same enemy, seen as its start byte */

    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx); /* build its turn from its three angles */
    t->visible = 0; /* not drawn */
    /* Normal size, no motion, no knock-down count, on no route (0xFF is none), what it collides with (the same mask
        as most enemies), no shadow, and the hit shape that nothing can hit (gEnemy60HitShape). The action it had
       before and its timers (the 8 bytes from unkC, which hold timer0 and timer1) are cleared; unkC80 is cleared too
       (what it is for is not known yet). */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->shadowDef = 0;
    t->hitShape = gEnemy60HitShape;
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

/* Action 1 (wait): runs the current step from its list of steps (gEnemy60WaitSteps; step 0 is Enemy60_CountDownStep).

   When the game runs it: every frame of the action. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_RunWaitAction(Thing *t) {
    gEnemy60WaitSteps[t->act[1]](t);
}

/* Action 1, step 0 (wait): counts the wait down, then starts action 2 (appear), step 0. The wait (timer1) is in
   frames at 30 a second, set by Enemy60_SetStepTimers.
   What the player sees: nothing yet; the enemy bides its time.
   Runs every frame it is in action 1, step 0 (from Enemy60_RunWaitAction).
   In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_CountDownStep(Thing *t) {
    if (--t->timer1 <= 0) {
        Enemy60_StartAction(t, 2, 0);
    }
}

/* Action 5 (hidden): runs the current step from its list of steps (gEnemy60HiddenSteps; steps 0 and 1 are both
   Enemy60_HideStep).

   When the game runs it: every frame of the action. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_RunHiddenAction(Thing *t) {
    gEnemy60HiddenSteps[t->act[1]](t);
}

/* Action 5 (hidden), steps 0 and 1: the enemy is not drawn, nothing can hit it and the players' aim skips it.

   When the game runs it: every frame of the action. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy60_HideStep(Thing *t) {
    t->visible = 0; /* not drawn */
    t->moveFlags = MOVE_NO_WALLS | MOVE_NO_HITS; /* for this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 9; /* players' aim skips it (1); what the 8 mark does is not known yet */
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

#ifndef VERSION_F2
/* Its actions, by number. */
void (*gEnemy60Actions[6])(Thing *) = {
    (void (*)(Thing *))Enemy60_Init, (void (*)(Thing *))Enemy60_RunWaitAction,
    (void (*)(Thing *))Enemy60_RunAppearAction, (void (*)(Thing *))Enemy60_UnusedActionThree,
    (void (*)(Thing *))Enemy60_UnusedActionFour, (void (*)(Thing *))Enemy60_RunHiddenAction,
};
#endif

#ifdef VERSION_F2
/* Its actions, by number. */
void (*gEnemy60Actions[6])(Thing *) = {
    (void (*)(Thing *))Enemy60_Init, (void (*)(Thing *))Enemy60_RunWaitAction, (void (*)(Thing *))func_006D6AD0,
    (void (*)(Thing *))func_006D6CB0, (void (*)(Thing *))func_006D6CC0, (void (*)(Thing *))Enemy60_RunHiddenAction,
};
#endif
