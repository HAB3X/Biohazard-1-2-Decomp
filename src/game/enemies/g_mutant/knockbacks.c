/* BOTH GAMES | game > enemies > g mutant > knockbacks.c */
/* The G mutant (enemy type 29): how a hit tilts its body parts, one row for each of its 34 parts.

   Each row is the most the part tilts each of two ways, and the frames it takes to come upright. Rows 12 and 16 tilt
   the other way, one of the two ways harder. GMutant_SwayHitParts picks the row by the part that was hit. */
#include "enemy_knock.h"

KnockDef gGMutantPartSways[34] = {
    /* 0 to 11 */
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    /* 12 to 19 */
    { -2000, -937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { -2000, -937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    /* 20 to 33 */
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 },
};
