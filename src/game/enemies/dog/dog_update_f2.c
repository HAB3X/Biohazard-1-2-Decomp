/* FILE 2 ONLY | game > enemies > dog > dog_update_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: the dog's update for a frame (Dog_Update), its moving action
   (Dog_RunMoveActionF2) and the hurt steps File 2 has of its own. */

#include "common.h"
#include "enemy_knock.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
#include "capcom/objhead.h"
#include "collection_f2.h"
#include "enemy_splash.h"
#include "gamma_hunter_f1.h"
#include "gamma_hunter.h"
#include "actord.h"
#include "game_enemies_dog_decls.h"
#include "enums/act_dog.h"


/* The dog's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0xCF0 - 0xCC];
    u8 slots[0x10];          /* 0xCF0 */
} Dog;


void Dog_StartStepTimers(Thing *t);
void Dog_ChooseAfterHitF2(Thing *t);
void Dog_StartDown(Thing *t);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
s32 Enemy_PickTarget(Thing *t, s32 a);
void Enemy_UpdateTargetRelation(Thing *t, ActorHead *target);

/* Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells
   the other players when its action changed.
   File 2 only. */
void Dog_Update(Thing *t) {
    Dog *dog = (Dog *)t;
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->pickup = t->targetIndex;
    t->enemyFlags &= ~0x2100;
    Enemy_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        result = Dog_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                Dog_StartStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006DA8A0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        Dog_MoveByMotionStep(t);
    } else {
        memset(dog->vel, 0, sizeof(dog->vel));
    }
    Dog_PitchToSlope(t);
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006DA968, dog->slots);
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Dog_Update's copy for another enemy (its hit, timers and step tables are its own: func_0058D7B0, func_0058D640,
   D_007186C0): no slope pitch, a call to func_0058DAC0 before its action, and while it lies (posture not 0) it is
   kept still and cannot be hit.
   File 2 only. */
void func_0058B640(Thing *t) {
    Dog *dog = (Dog *)t;
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x2100;
    Enemy_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        result = func_0058D7B0(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                func_0058D640(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    func_0058DAC0(t);
    D_007186C0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement((DrawObjFull *)t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_00718718, dog->slots);
    if (t->posture != 0) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* File 2's version of Dog_RunMoveAction: the target is picked in steps 3 to 7.
   File 2 only. */
void Dog_RunMoveActionF2(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    if (t->act[1] >= 3 && t->act[1] <= 7) {
        Enemy_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->shadowDef = *(void **)0x249CB0;
    }
    D_0071C590[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 3) {
        Enemy_DripBlood(t, &t->unkC37);
    }
}

/* File 2's version of Dog_RecoilStep: plays motion 0x1B, then picks what follows with Dog_ChooseAfterHitF2.
   File 2 only. */
void Dog_RecoilStepF2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x1B, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Dog_ChooseAfterHitF2(t);
        }
        break;
    }
}

/* File 2's version of Dog_FallDownStep: plays motion 0x1C, then goes to action 4.
   File 2 only. */
void Dog_FallDownStepF2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x1C, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Picks the next action when the target is within 200 units; from further away it goes to action 1, step 2.
   File 2 only. */
void Dog_ChooseByDistance(Thing *t) {
    if (t->targetDist < 200.0f) {
        choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
    } else {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[0] = DOG_ACT_RUN_MOVE_ACTION_F2;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        Dog_StartStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Starts the motion of a dog that has just been set up: lying down (from frame 102 of its lying motion) in action 4,
   else the motion in the action's fourth number.
   File 2 only. */
void Dog_StartSetupMotion(Thing *t) {
    if (t->act[0] == DOG_ACT_RUN_DOWN_ACTION_F2) {
        Enemy_StartMotionF2(t, 0x24, 102.0f, 0.0f);
    } else {
        Enemy_StartMotionF2(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}
