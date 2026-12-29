/* BOTH GAMES | include > g_mutant_health.h */
#ifndef G_MUTANT_HEALTH_H
#define G_MUTANT_HEALTH_H

#include "common.h"

/* Health percentage covered by each step and its chance to keep the pattern. */
typedef struct {
    s8 healthShare;
    u8 chance;
} HpStep;
extern HpStep gGMutantKeepChances[4];
extern u8 gGMutantFlinchMotionsSide1[8];
extern u8 gGMutantFlinchMotionsSide2[8];

extern u8 gGMutantStaggerMotionsSide1[8];
extern u8 gGMutantStaggerMotionsSide2[8];

#endif
