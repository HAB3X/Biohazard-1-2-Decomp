/* BOTH GAMES | include > game_enemies_dog_decls.h */
#ifndef GAME_ENEMIES_DOG_DECLS_H
#define GAME_ENEMIES_DOG_DECLS_H

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "common.h"
#include "game_enemies_dog_file_types.h"
#include "thing.h"

extern DogScaleRow D_006DA9A0;
extern void (*D_006DA8C0[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_006DA910[])(Thing *t);
extern void (*jtbl_006DA930[])(Thing *t);
extern void (*jtbl_006DA950[])(Thing *t);
extern void (*jtbl_006DA900[])(Thing *t);
extern void *D_0023AC98[];
extern void *D_0023AC9C[];
extern Vec4f *D_0023ACA0[];
extern Vec3 D_006DA9B0;
extern void (*jtbl_0071C5D0[])(ActorD *a);
extern void (*jtbl_0071C5F0[])(ActorD *a);
extern void (*jtbl_0071C610[])(ActorD *a);
void Dog_PickIdleStepF2();
extern void (*D_006DA8A0[])(Thing *t); /* its actions */
extern void (*D_0071C590[])(Thing *t); /* the steps of action 1 */

s32 func_0058D7B0(Thing *t);
void Enemy16_StayAtWaterSurface();
void Char_RotatedDisplacement(DrawObjFull *o);
void Enemy16_SetStepTimer();
extern void (*D_007186C0[])(Thing *);
extern u8 D_00718718[];

/* The head-track members of the dog. */
typedef struct {
    u8 pad0[VER(0xD02, 0xD1A)];
    s16 trackTimer;     /* 0xD02 / 0xD1A */
    s16 stepX;          /* 0xD04 */
    s16 stepY;          /* 0xD06 */
    s16 curX;           /* 0xD08 */
    s16 curY;           /* 0xD0A */
} DogTrackView;

#endif
