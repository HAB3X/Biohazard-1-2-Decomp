// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > targeting > enemy_decay_interest_f1.c */
/* Lets an enemy's interest in one player or partner fade. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_decay_interest_f1_decls.h"


/* Lets an enemy's interest in one player or partner fade.

   In: t, the enemy; unused; divisorIdx picks one of eight speeds (D_006FB4C0); group 0 is players, 1 partners; slot is
   which one. Out: nothing; the interest drops by 2500 divided by the speed number, plus 1. If that takes it below 0,
   or it was 0x2000 (8192) or more, it is put back to 0.
   When the game runs it: as an enemy updates its interest, for each player or partner it does not sense (no decompiled
   caller found yet).

   Code note: this C does what the original does, but does not yet rebuild the same machine code (the line above),
   so the build uses the original's code here.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy_DecayInterest(Thing *t, u32 dist, u8 divisorIdx, u8 group, u8 slot) {
    dist = 2500;
#ifdef VERSION_F2
    dist /= D_006FB4C0[divisorIdx & 7];
#else
    dist /= D_006FB4C0[divisorIdx];
#endif
    t->interest[group][slot] -= (s16)(dist + 1);
    if (t->interest[group][slot] < 0 || t->interest[group][slot] > 0x1FFF) {
        t->interest[group][slot] = 0;
    }
}
