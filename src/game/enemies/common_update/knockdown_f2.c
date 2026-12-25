/* FILE 2 ONLY | game > enemies > common update > knockdown_f2.c */
/* The knock-down points a hit adds (Enemy_AddKnockDown). Hits add up until an enemy's counter reaches 1000 and it
   falls over; the counter drops 30 points a second.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"

/* Points per hit: one row per difficulty (0 to 3), one column per kind of hit (unkC28, 0 to 7). The hit's strength
   scales them as a percentage. */
u16 D_007374B0[4][8] = {
    { 142, 160, 184, 218, 270, 355, 526, 1023 },
    { 127, 142, 160, 184, 218, 270, 355, 526 },
    { 78, 87, 99, 116, 142, 184, 270, 355 },
    { 78, 87, 99, 116, 142, 184, 270, 355 },
};
