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
    u8 padC50[VER(0xD12 - 0xC50, 0xD2A - 0xC6C)];
    s16 cueTicks;               /* 0xD12 / 0xD2A: counts down to its next sound or effect cue */
    u8 padD14[0xD1A - 0xD14];
    u8 hitSide;                 /* 0xD1A / 0xD32: the side it was hit on: 1 one side, else the other */
    u8 padD1B[0xD23 - 0xD1B];
    u8 pattern;                 /* 0xD23 / 0xD3B: the row of its pattern of moves */
    u8 cursor;                  /* 0xD24 / 0xD3C: its place in that row */
    u8 padD25[0xD27 - 0xD25];
    u8 hurtMotion;              /* 0xD27 / 0xD3F: which of the eight motions of the side's list comes next */
    u8 padD28[0xD2B - 0xD28];
    u8 hidden;                  /* 0xD2B / 0xD43: its target was hidden last frame */
    u8 hitToShow;               /* 0xD2C / 0xD44: a hit it has not shown yet */
} GMutantRecord;

/* The G-Mutant's steps that other files of the G-Mutant call. */

/* from g_mutant.c */
s32 GMutant_IdleIfNotRoomOwner(Thing *t);
s32 GMutant_GetStrikeBlendFrames(Thing *t);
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
