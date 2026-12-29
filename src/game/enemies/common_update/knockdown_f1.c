/* FILE 1 ONLY | game > enemies > common update > knockdown_f1.c */
/* The knock-down points a hit adds (Enemy_AddKnockDown). Hits add up until an enemy's counter reaches the limit
   its type sets and it is knocked down; the counter drops 15 points a second. */
#include "common.h"

/* Points per hit: one row per difficulty (0 to 3), one column per kind of hit (unkC28, 0 to 7). */
s16 D_006F6EE0[4][8] = {
    { 142, 160, 184, 218, 270, 355, 526, 1023 },
    { 127, 142, 160, 184, 218, 270, 355, 526 },
    { 78, 87, 99, 116, 142, 184, 270, 355 },
    { 24, 24, 82, 92, 99, 116, 142, 218 },
};
