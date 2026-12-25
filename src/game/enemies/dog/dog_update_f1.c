/* FILE 1 ONLY | game > enemies > dog > dog_update_f1.c */
/* Cerberus, the zombie dog (enemy type 2), File 1: the dog's update for a frame (Dog_Update) and two looks at the
   floor ahead.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "enemy_knock.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "enemy.h"
#include "dog.h"
#include "enemy_update.h"
#include "capcom/objhead.h"
#include "enemy_ai.h"
#include "enemy_splash.h"
#include "actord.h"
#include "game_enemies_dog_decls.h"
#include "enums/act_dog.h"


/* The dog's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0xCD8 - 0xCC];
    u8 slots[0x10];          /* 0xCD8 */
} UpdateDog;


void Dog_StartStepTimers(Thing *t);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Enemy_RunKnockbacks();

/* Runs the dog for one frame.

   When the game runs it: every frame, for each dog in the room. In: t, the dog. Out: nothing.

   In order: it keeps where it was and how it was turned; clears this frame's move flags; answers a hit, if one came
   (Dog_TakeHit; a new step gets its timers, and the other players are told); a dog with no health is skipped by
   players' and partners' aim; runs its action (gDogActions); moves it by its animation (or not, when the step says
   so); tilts it to the slope; puts it on the list of things that can be hit; runs its knock-back; and tells the other
   players when anything changed.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in dog_update_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_Update(Thing *t) {
    UpdateDog *dog = (UpdateDog *)t;
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->pickup = t->targetIndex;
    t->enemyFlags &= ~0x100;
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

/* Looks at the floor 60 game units ahead in the direction the dog moves. Answers 2 when that floor or the one it stands
   on is a slope (floor kind 1); 1 when the floor ahead is more than 5 game units higher or lower; else 0 (also when it
   does not move).
   Called while the dog tumbles off a ledge. Heights are game units.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s8 Dog_ClassifyFloorAhead(Thing *t) {
    UpdateDog *dog = (UpdateDog *)t;
    u8 kind;
    f32 ahead[3];
    f32 dir[3];
    f32 len;
    f32 floorHeight;
    f32 diff;
    f32 height;

    if ((len = flvecCalcLength(dog->vel)) <= 0.0f) {
        return 0;
    }
    floorHeight = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    Vec3_Scale(dir, dog->vel, 60.0f / len);
    Vec3_Add(ahead, dir, t->pos);
    ahead[1] = Coll_GetFloorHeight(ahead, &kind, 0xFF);
    height = ahead[1];
    if (kind == 1 || t->floorKind == 1) {
        return 2;
    }
    diff = height > floorHeight ? height - floorHeight : floorHeight - height;
    return diff > 5.0f;
}

/* Answers 1 when the floor 60 game units off toward the target is more than 20 game units below the dog, else 0. After
   a knock through the air (action 3, step 4) or during a bite (action 2, step 2) it looks a quarter turn round from
   the target instead.
   Called when the dog starts to tumble. Heights are game units.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s8 Dog_IsDropAheadTowardTarget(Thing *t) {
    f32 probe[3];
    u8 kind;
    s32 angle;

    angle = (s16)Enemy_GetAngleFromPlayer(&t->actor, ((Thing *)t->target)->kind);
    if (t->prevAct[0] == 3 && t->prevAct[1] == 4) {
        angle = (s16)(angle + 0x4000);
    } else if (t->act[0] == DOG_ACT_ATTACK && t->act[1] == 2) {
        angle = (s16)(angle + 0x4000);
    }
    probe[0] = t->pos[0] + 60.0f * func_3400C0(angle);
    probe[1] = t->pos[1];
    probe[2] = t->pos[2] + 60.0f * func_340100(angle);
    probe[1] = Coll_GetFloorHeight(probe, &kind, 0xFF);
    if (probe[1] < t->pos[1] - 20.0f) {
        return 1;
    }
    return 0;
}
