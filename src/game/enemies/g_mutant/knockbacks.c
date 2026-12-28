/* BOTH GAMES | game > enemies > g mutant > knockbacks.c */
/* The G mutant (enemy type 29): how a hit pushes it, one row for each kind of hit (34 kinds).

   Each row is a push forward, a push sideways and how many frames the push lasts. Rows 12 and 16 push it the other way
   and harder. The enemy's knock-back code (GMutant_SwayHitParts) picks the row by the kind of hit.

   Games: Both games.
   Versions: Japanese. */
#include "enemy_knock.h"

KnockDef D_006E0580[34] = {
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
