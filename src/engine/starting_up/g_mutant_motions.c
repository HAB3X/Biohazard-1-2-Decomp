/* BOTH GAMES | engine > starting up > g_mutant_motions.c */
/* Both games keep the G-Mutant's motion choices and health steps in MAIN. */
#include "g_mutant_health.h"

/* Flinch and stagger each select one of two sequences by side. */
u8 gGMutantFlinchMotionsSide1[8] = {  9, 10, 11, 10,  9, 11,  9, 10 };
u8 gGMutantFlinchMotionsSide2[8] = { 12, 13, 14, 13, 12, 14, 12, 13 };
u8 gGMutantStaggerMotionsSide1[8] = { 28, 27, 28, 26, 28, 28, 27, 26 };
u8 gGMutantStaggerMotionsSide2[8] = { 31, 30, 31, 29, 31, 31, 30, 29 };

/* With less health left, the pattern is more likely to keep step 5 or 6. */
HpStep gGMutantKeepChances[4] = {
    { 20, 60 },
    { 20, 40 },
    { 30, 35 },
    { 30, 25 },
};
