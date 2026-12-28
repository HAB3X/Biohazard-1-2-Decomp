/* BOTH GAMES | include > g_mutant.h */
#ifndef G_MUTANT_H
#define G_MUTANT_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

/* The G mutant's own part of its record, from where the shared Enemy leaves each type its own use. */
typedef struct {
    u8 enemy[ENM_VER(0xC44, 0xC60)];
    f32 route[3];               /* 0xC44 / 0xC60: Enemy.goalPos */
    u8 padC50[VER(0xD1A - 0xC50, 0xD32 - 0xC6C)];
    u8 hitSide;                 /* 0xD1A / 0xD32: the side it was hit on: 1 one side, else the other */
    u8 padD1B[0xD27 - 0xD1B];
    u8 hurtMotion;              /* 0xD27 / 0xD3F: which of the eight motions of the side's list comes next */
    u8 padD28[0xD2B - 0xD28];
    u8 hidden;                  /* 0xD2B / 0xD43: its target was hidden last frame */
} GMutantRecord;

/* The G-Mutant's steps that other files of the G-Mutant call. */

/* from g_mutant.c */
s32 GMutant_IdleIfNotRoomOwner(Thing *t);
s32 GMutant_GetStaggerBlendFrames(Thing *t);
s32 GMutant_IsInStaggerMotion(Thing *t);
u8 GMutant_GetKeepChanceFromHealth(Thing *t);
void GMutant_StepPatternCursor(Thing *t);

/* from g_mutant_choose_next.c */
void GMutant_ChooseNext(Thing *t);

/* from g_mutant_f1.c */
s32 GMutant_GlideTestReturnsZero(void);

/* from g_mutant_hit_effect_f2.c */
void GMutant_RunHitEffect(Thing *t);

/* from g_mutant_hurt_and_glide_f1.c */
void GMutant_StartFollowPattern(Thing *t);

/* from g_mutant_pattern_choice.c */
void GMutant_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void GMutant_StartNextPatternStep(Thing *t);

#endif
