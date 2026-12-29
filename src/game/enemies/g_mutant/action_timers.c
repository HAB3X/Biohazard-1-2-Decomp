/* BOTH GAMES | game > enemies > g mutant > action_timers.c */
/* The G mutant (enemy type 29): how long it waits before its next move.

   When it chooses its next move or glides, it picks one of the first eight waits at random (random_number(1) & 7): 20,
   18, 16, 14, 12, 10, 8 or 6 seconds, in frames at 30 a second. The same eight are written seven times more, and a row
   of 0x7FFF ends the table; only the first eight are ever picked. */
#include "common.h"

u16 D_0070BF30[64] = {
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
};
