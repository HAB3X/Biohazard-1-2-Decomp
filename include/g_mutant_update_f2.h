/* FILE 2 ONLY | include > g_mutant_update_f2.h */
#ifndef G_MUTANT_UPDATE_F2_H
#define G_MUTANT_UPDATE_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "object.h"
#include "game.h"
#include "object.h"
#include "thing.h"
#include "row_views_f2.h"

typedef struct {
    s16 x;              /* 0x00 */
    s16 z;              /* 0x02 */
    s16 unk4[2];
    s16 dx;             /* 0x08 */
    s16 dz;             /* 0x0A */
    s16 unkC[2];
    u8 state;           /* 0x10 */
    u8 part;            /* 0x11 */
    u8 wait;            /* 0x12 */
    u8 unk13;
} PartTip;

typedef struct {
    s16 x;              /* 0x00 */
    s16 z;              /* 0x02 */
    s16 frames;         /* 0x04 */
} TipDef;

/* A tentacle's tip or its target. */
typedef struct {
    u8 unk0[0x50];
    Mat44 mtx;          /* 0x50 */
    u8 unk90[0x12C - 0x90];
    Vec3 hitDir;        /* 0x12C */
    u8 unk138[0xCF0 - 0x138];
    PartTip tips[2];    /* 0xCF8 */
} MutantTips;

typedef struct {
    u8 unk0[0x820];
    BonePlace *parts[60];
} MutantModel;

typedef struct {
    u8 unk0[0x115];
    u8 touchFlags;      /* 0x115 */
    u8 touched;         /* 0x116 */
    u8 unk117[0xC4E - 0x117];
    s16 stagger;        /* 0xC4E */
    u8 unkC50[0xD20 - 0xC50];
    s32 sound;          /* 0xD20 */
    u8 unkD24[4];
    s16 throwWait;      /* 0xD28 */
    u8 unkD2A[2];
    s16 soundWait;      /* 0xD2C */
    u8 unkD2E[2];
    s16 throwEvery;     /* 0xD30 */
    u8 unkD32[7];
    u8 cues;            /* 0xD39 */
    u8 oldCues;         /* 0xD3A */
    u8 unkD3B[2];
    u8 place;           /* 0xD3D */
    u8 player;          /* 0xD3E */
    u8 unkD3F[2];
    s8 moveWait;        /* 0xD41 */
    s8 burstWait;       /* 0xD42 */
} GMutantView;

extern TipDef D_006E0580[];
extern u8 D_0024B1D0;
extern DrawObjFull gPlayers[];
extern ActorF2 *D_0024B180;
extern f32 D_0024B178;
extern s16 D_0024B188;
extern u8 D_0023AD08[8];
extern u8 D_00710106[][60];
extern u8 D_00710107[][60];
extern u8 D_006E06A1[][2];
extern void (*D_00721240[])(ActorF2 *o);

void Model_SetPartRotation();
f32 Enemy_GetPlayerDistance();
void Enemy_DecayKnockDown();
void GMutant_NextStaggerMotion();
void Enemy_UpdatePlayerInterest(Thing *, f32, s32, f32, s32);
void GMutant_TakeHit();
void GMutant_RunPendingCues();
void Enemy_MoveByMotion();
void *memset(void *, int, u32);
void Enemy_AddToHittableList();
void GMutant_SwellJoint();
s32 GMutant_CanAct();
s8 GMutant_LookBehind();
s32 GMutant_IsOneWaiting();
u16 random_number(s32 n);
void Geom_PitchAndHeadingTo(s16 *out, f32 *from, f32 *to);
s32 GMutant_MoveWaitingOne();
void Effect_SpawnFloorBurst();
void request_spatial_actor_sound_bank12();
void GMutant_SendAction();

void GMutant_SwayHitParts(MutantTips *o);
void GMutant_Update(ActorF2 *o);

#endif
