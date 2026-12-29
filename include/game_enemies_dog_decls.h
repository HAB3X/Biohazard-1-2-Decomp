/* BOTH GAMES | include > game_enemies_dog_decls.h */
#ifndef GAME_ENEMIES_DOG_DECLS_H
#define GAME_ENEMIES_DOG_DECLS_H

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "common.h"
#include "game_enemies_dog_file_types.h"
#include "thing.h"

extern DogScaleRow gDogDropInReach; /* how far a dropping-in dog is carried */
extern void (*gDogActions[])(Thing *t); /* its actions */
extern void (*gDogMoveSteps[])(Thing *t); /* the steps of action 1 */
extern void (*gDogAttackSteps[])(Thing *t);
extern void (*gDogHurtSteps[])(Thing *t);
extern void (*gDogDownSteps[])(Thing *t);
extern void (*gDogHiddenSteps[])(Thing *t);
extern void (*gDogHurtStepsF2[])(ActorD *a); /* File 2's tables, typed by its own record */
extern void (*gDogDownStepsF2[])(ActorD *a);
extern void (*gDogHiddenStepsF2[])(ActorD *a);
extern void *gDogShadowDefs[];
extern void *gDogHitShapes[];
extern Vec4f *D_0023ACA0[];
extern Vec3 gDogSlopeProbe;
void Dog_PickIdleStepF2();

s32 Enemy16_TakeHit();
void Enemy16_StayAtWaterSurface();
void Char_RotatedDisplacement(DrawObjFull *o);
void Enemy16_SetStepTimer();
extern void (*gEnemy16Actions[])(Thing *);
extern u8 D_00718718[];

/* The head-track members of the dog. */
typedef struct {
    u8 pad0[ENM_VER(0xD02, 0xD1A)];
    s16 trackTimer;     /* 0xD02 / 0xD1A */
    s16 stepX;          /* 0xD04 */
    s16 stepY;          /* 0xD06 */
    s16 curX;           /* 0xD08 */
    s16 curY;           /* 0xD0A */
} DogTrackView;

#endif
