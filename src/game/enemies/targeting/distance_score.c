/* BOTH GAMES | game > enemies > targeting > distance_score.c */
/* Enemies choosing a target: the numbers that turn distance into a score.

   Enemy_RaiseInterest starts each score at 400 and takes off twice the target's distance divided by one of these eight
   numbers; the bigger the number, the less distance counts.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"

s32 D_006FB4A0[8] = { 532, 266, 176, 132, 88, 76, 66, 60 };
