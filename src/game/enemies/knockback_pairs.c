/* BOTH GAMES | game > enemies > knockback_pairs.c */
/* Enemies shaking from a blow: two of the tables Enemy_RunKnockbacks reads. Each table has two entries (one per "shake"
   slot of an enemy); an entry gives the push sideways, the push forwards, and the number of frames over which it dies
   away.

   Games: Both games.
   Versions: Japanese. */
#include "enemy_knock.h"

KnockDef D_006DA968[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef gSeveredArmsKnockbacks[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -8000, -3750, 6 },
};
