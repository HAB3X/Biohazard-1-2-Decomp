/* BOTH GAMES | include > g_mutant_update.h */
#ifndef G_MUTANT_UPDATE_H
#define G_MUTANT_UPDATE_H

/* The G mutant's own numbers, as its update reads them. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "model.h"
#include "vu0.h"
#include "enemy_knock.h"

typedef struct {
    union {
        Thing thing;
        struct {
            u8 unk0[ENM_VER(0xCD8, 0xCF0)];
            Knock knocks[2]; /* 0xCD8 / 0xCF0: the parts a hit pushes */
        };
        struct {
            u8 unkUpTo116[0x116];
            u8 touched;         /* 0x116 */
            u8 unk117[ENM_VER(0xD08, 0xD20) - 0x117];
            s32 sound;          /* 0xD08 / 0xD20 */
            u8 unkD0C[4];
            s16 throwWait;      /* 0xD10 / 0xD28 */
            u8 unkD12[2];
            s16 soundWait;      /* 0xD14 / 0xD2C */
            u8 unkD16[2];
            s16 throwEvery;     /* 0xD18 / 0xD30 */
            u8 unkD1A[7];
            u8 cues;            /* 0xD21 / 0xD39 */
            u8 oldCues;         /* 0xD22 / 0xD3A */
            u8 unkD23[2];
            u8 place;           /* 0xD25 / 0xD3D */
            u8 player;          /* 0xD26 / 0xD3E */
            u8 unkD27[2];
            s8 moveWait;        /* 0xD29 / 0xD41 */
            s8 burstWait;       /* 0xD2A / 0xD42 */
        };
    };
} GMutantUpdate;

extern KnockDef gGMutantPartSways[]; /* by part: how far a hit pushes it (knockbacks.c) */
extern u8 gFrameStep;
extern void (*gGMutantActions[])(Thing *); /* what it does, by act[0] (step_tables_f1.c) */
f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void Enemy_DecayKnockDown(Thing *t);
void GMutant_NextStaggerMotion(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 a, s32 b, f32 c, s32 d);
void GMutant_TakeHit(Thing *t);
void GMutant_RunPendingCues(Thing *t);
void Enemy_MoveByMotion(Thing *t);
void *memset(void *p, s32 c, u32 n);
void Enemy_AddToPushList(Thing *t);
void GMutant_SwayHitParts(GMutantUpdate *t);
void GMutant_SwellJoint(Thing *t, u8 no);
s8 GMutant_LookBehind(Thing *t);
s32 GMutant_IsLarvaWaiting(void);
s32 GMutant_ReleaseLarva(f32 *pos, s16 yaw, s16 mode);
void Effect_SpawnFloorBurst(void *owner, f32 *pos, s32 mode);
void request_spatial_actor_sound_bank12();
void GMutant_SendAction(Thing *t);
void Model_SetPartRotation(DrawObjFull *o, u8 part, s16 *turn);

#endif
