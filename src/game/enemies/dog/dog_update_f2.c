/* FILE 2 ONLY | game > enemies > dog > dog_update_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: the dog's update for a frame (Dog_Update), a copy of it for another
   enemy, its moving action (Dog_RunMoveActionF2), two hurt steps, a choice by distance and its first animation.

   File 2's step lists are in dog_f2.c's file top.

   Games: File 2 only.
   Versions: Japanese. */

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

/* Runs the dog for one frame.

   When the game runs it: every frame, for each dog in the room. In: t, the dog. Out: nothing.

   In order: it keeps where it was and how it was turned; clears this frame's move flags; answers a hit, if one came
   (Dog_TakeHit; a new step gets its timers, and the other players are told); a dog with no health is skipped by
   players' and partners' aim; runs its action (gDogActions); moves it by its animation (or not, when the step says
   so); tilts it to the slope; puts it on the list of things that can be hit; runs its knock-back; and tells the other
   players when anything changed.
   Name: worked out from what it does.

   How the games differ: File 1 has its own, in dog_update_f1.c; File 2 clears one more enemy flag (0x2000) each frame.

   Games: File 2 only.
   Versions: Japanese. */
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
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    gDogActions[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        Dog_MoveByMotionStep(t);
    } else {
        memset(dog->vel, 0, sizeof(dog->vel));
    }
    Dog_PitchToSlope(t);
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, D_006DA968, dog->slots);
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Dog_Update's copy for another enemy: the same order of work, but with that enemy's own hit answer, step timers and
   table of actions (all still machine code). It also runs one more function of its own before its action (still
   machine code), is not tilted to the slope, and while it lies down (its posture is not 0) nothing can hit it or aim
   at it.
   Runs every frame for that enemy. File 2's table of enemy updates (update_slots_f2.c) gives it to enemy type 20, the
   type the enemy list names the regis licker; that it is a dog-like update for that type is not checked further.

   Games: File 2 only.
   Versions: Japanese. */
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
        result = Enemy16_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                Enemy16_SetStepTimer(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    Enemy16_StayAtWaterSurface(t);
    D_007186C0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement((DrawObjFull *)t);
    }
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, D_00718718, dog->slots);
    if (t->posture != 0) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Action 1, moving: runs the step the dog is in (gDogMoveSteps). Once a frame it notes which players it can see; in
   steps 3 to 7 it also picks its target. On a step's first frame it is drawn at full colour with its shadow. In steps
   0 to 2 it may drip blood.
   Runs every frame while the dog moves about.
   Name: worked out from what it does.

   How the games differ: File 1 has its own, Dog_RunMoveAction (targets in steps 4 to 12, blood in 0 to 3).

   Games: File 2 only.
   Versions: Japanese. */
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
    gDogMoveSteps[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 3) {
        Enemy_DripBlood(t, &t->unkC37);
    }
}

/* Action 3, step 2: the dog recoils from a hit (animation 0x1B, its recoil, once), then Dog_ChooseAfterHitF2 decides
   what follows.
   Runs every frame of the step; you see the dog recoil from your shot.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_RecoilStep plays animation 0x20.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_RecoilStepF2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x1B, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_ChooseAfterHitF2(t);
        }
        break;
    }
}

/* Action 3, step 3: the dog falls over (animation 0x1C, its fall, once), then goes down (Dog_StartDown).
   Runs every frame of the step; you see the dog fall over.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_FallDownStep plays animation 0x21 and can tumble off a slope.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_FallDownStepF2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(t, 0x1C, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Chooses what the dog does on finding a target: within 200 game units it chooses as usual (Dog_ChooseNextAction);
   further off it reacts to the target first (action 1, step 2).
   Called when the idle dog finds a target. Distances are game units.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_ChooseByDistance(Thing *t) {
    if (t->targetDist < 200.0f) {
        Dog_ChooseNextAction(t);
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

/* Starts the first animation of a dog that has just been set up: a dog that starts down (action 4) lies still (frame
   102 of animation 0x24, lying); any other starts the animation number its set-up gave it (kept with its step).
   Called once, at set-up.
   Name: worked out from what it does.

   How the games differ: File 1's copy, in dog_motion_and_actions.c, lies with animation 0x2B.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_StartSetupMotion(Thing *t) {
    if (t->act[0] == DOG_ACT_RUN_DOWN_ACTION_F2) {
        Enemy_StartMotionF2(t, 0x24, 102.0f, 0.0f);
    } else {
        Enemy_StartMotionF2(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}
