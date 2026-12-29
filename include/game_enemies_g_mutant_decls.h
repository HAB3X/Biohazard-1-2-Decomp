/* BOTH GAMES | include > game_enemies_g_mutant_decls.h */
#ifndef GAME_ENEMIES_G_MUTANT_DECLS_H
#define GAME_ENEMIES_G_MUTANT_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 gGMutantFlinchMotionsSide1[8];
extern u8 gGMutantFlinchMotionsSide2[8];
extern f32 gGMutantAnimSpeed;
extern s8 D_0023BF2C;
extern u16 D_0070BF30[];
extern s16 gLoopIndex;

extern void (*gGMutantMoveSteps[])(Thing *);
extern void (*gGMutantDeadSteps[])(Thing *);
extern void (*gGMutantAttackSteps[])(Thing *t);
extern s16 D_006DF5F0[];
extern s16 D_006DF5F6[];
extern void (*gGMutantHurtSteps[])(Thing *); /* the steps of action 3 */
extern void (*gGMutantFollowSteps[])(Thing *t); /* the steps of action 5 */
extern void (*gGMutantHurtSteps[])(Thing *); /* the steps of action 3 */
extern u8 gGMutantFollowPatterns[][6]; /* the patterns: steps of action 5, 0xFF ends one */
extern u8 gGMutantKeptLayers[][5]; /* per variation: each layer's motion bank */
extern s16 D_00720774[][3];
extern u8 gGMutantKeptLayers[][5];

#endif
