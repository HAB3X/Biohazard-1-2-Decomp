/* FILE 2 ONLY | include > enemy_choose_answer_to_target_f2.h */
#ifndef ENEMY_CHOOSE_ANSWER_TO_TARGET_F2_H
#define ENEMY_CHOOSE_ANSWER_TO_TARGET_F2_H

#include "object.h"
#include "thing.h"
#include "common.h"

/* An enemy, as far as how it chooses. */
typedef struct ChoosingEnemy {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x24 - 0xC];
    struct ChoosingEnemy *target; /* 0x24 */
    u8 unk28[0x540 - 0x28];
    s16 health;         /* 0x540 */
    s16 healthMax;      /* 0x542 */
    u8 unk544[7];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0xBB2 - 0x54C];
    u8 condition;       /* 0xBB2 */
    u8 unkBB3[0xBEC - 0xBB3];
    f32 dist;           /* 0xBEC */
    u8 unkBF0[0xC44 - 0xBF0];
    u8 policy;          /* 0xC44 */
    u8 unkC45[0xC58 - 0xC45];
    f32 reach;          /* 0xC58 */
} ChoosingEnemy;



/* match: declared here as the original's caller saw it. */
s32 Npc_MayInteractWith(void *, void *, u32, f32, s32);
s32 Enemy_Notices(void *, void *, s32, f32, s32);
u16 random_number();

s32 Enemy_ChooseAnswerToTarget(ChoosingEnemy *o, u32 range, s32 kind, f32 far);

#endif
