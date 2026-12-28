/* FILE 1 ONLY | include > g_mutant_update_f1.h */
#ifndef G_MUTANT_UPDATE_F1_H
#define G_MUTANT_UPDATE_F1_H

/* The G-Mutant's own numbers as File 1's update reads them. File 2's are in g_mutant_update_f2.h, under the same
   names. */

#include "common.h"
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
            u8 unk0[ENM(0xCD8)];
            Knock knocks[2]; /* 0xCD8: the parts a hit pushes */
        };
        struct {
            u8 unkUpTo116[0x116];
            u8 touched;         /* 0x116 */
            u8 unk117[ENM(0xD08) - 0x117];
            s32 sound;          /* 0xD08 */
            u8 unkD0C[4];
            s16 throwWait;      /* 0xD10 */
            u8 unkD12[2];
            s16 soundWait;      /* 0xD14 */
            u8 unkD16[2];
            s16 throwEvery;     /* 0xD18 */
            u8 unkD1A[7];
            u8 cues;            /* 0xD21 */
            u8 oldCues;         /* 0xD22 */
            u8 unkD23[2];
            u8 place;           /* 0xD25 */
            u8 player;          /* 0xD26 */
            u8 unkD27[2];
            s8 moveWait;        /* 0xD29 */
            s8 burstWait;       /* 0xD2A */
        };
    };
} GMutantUpdate;

extern KnockDef D_006E0580[]; /* by part: how far a hit pushes it (knockbacks.c) */
extern u8 gFrameStep;
extern void (*D_006E04E0[])(Thing *); /* what it does, by act[0] (step_tables_f1.c) */
f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void Enemy_DecayKnockDown(Thing *t);
void GMutant_NextStaggerMotion(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 a, s32 b, f32 c, s32 d);
void GMutant_TakeHit(Thing *t);
void GMutant_RunPendingCues(Thing *t);
void Enemy_MoveByMotion(Thing *t);
void *memset(void *p, s32 c, u32 n);
void Enemy_AddToHittableList(Thing *t);
void GMutant_SwayHitParts(GMutantUpdate *t);
void GMutant_SwellJoint(Thing *t, u8 no);
s8 GMutant_LookBehind(Thing *t);
s32 GMutant_IsOneWaiting(void);
s32 GMutant_MoveWaitingOne(f32 *pos, s16 yaw, s16 mode);
void Effect_SpawnFloorBurst(void *owner, f32 *pos, s32 mode);
void request_spatial_actor_sound_bank12();
void GMutant_SendAction(Thing *t);
void Model_SetPartRotation(DrawObjFull *o, u8 part, s16 *turn);

#endif
