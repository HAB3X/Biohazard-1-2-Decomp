/* BOTH GAMES | game > enemies > targeting > random_waits.c */
/* Enemies waiting: tables of random waits. A wait is picked from eight columns with equal chances, so a number that
   appears more often is picked more often.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"

/* Short waits (in 60ths of a second): the enemy's waitRow picks the row. */
s16 D_006F7840[8][8] = {
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 8, 8, 10, 10, 14, 14, 16, 20 },
};

/* The waits Enemy_GetRandomLongWait picks from (frames: 1 to 7 seconds), and those Enemy_RandomWaitFrames picks from.
   The same for every enemy. */
s16 D_006F78C0[8] = { 60, 90, 120, 180, 240, 300, 360, 420 };
s16 D_006F78D0[8] = { 2, 2, 3, 3, 4, 4, 5, 6 };
