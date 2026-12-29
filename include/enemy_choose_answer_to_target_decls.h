/* BOTH GAMES | include > enemy_choose_answer_to_target_decls.h */
#ifndef ENEMY_CHOOSE_ANSWER_TO_TARGET_DECLS_H
#define ENEMY_CHOOSE_ANSWER_TO_TARGET_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[VER(0x544, 0x540)];
    s16 hp;
    s16 maxHp;
    u8 pad548[VER(0x54F, 0x54B) - VER(0x544, 0x540) - 4];
    s8 motionKind;
    u8 pad550[CHR_VER(0xB9B, 0xBB2) - VER(0x54F, 0x54B) - 1];
    u8 unkB9B;
} VictimPolicyView;

s32 Enemy_NoticesCharacter(void *t, void *p, u32 range, f32 far, s32 a);
u16 random_number(s32 n);
s32 Enemy_Notices(void *t, void *p, u32 range, f32 far, s32 a);
#endif
