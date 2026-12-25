/* BOTH GAMES | game > not sorted yet > hide_actor.c */
/* Hiding an enemy: one function. In File 1 it sits between two of type 58's functions
   (enemies/type_58/enemy58_f1.c), so it is likely type 58's; in File 2 its neighbours are in other files, so it
   stays here, built for both games.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"

/* The set-up of one variant of enemy type 58 (File 1: variant 3, the last row of gEnemy58VariantInits; File 2: rows
   0, 1 and 4 of D_0073F170): hides the enemy and its shadow, clears its first four settings (params 0 to 3; type 58
   picks its shadow and hit shape from two of them right after this, so it gets the first of each) and takes all its
   health, so it starts out already destroyed. The player does not see it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_HideAndZeroHealth(Thing *t) {
    t->visible = 0; /* not drawn */
    t->shadow = 0;
    t->params[0] = 0;
    t->params[3] = 0;
    t->params[2] = 0;
    t->params[1] = 0;
    t->hp = 0; /* no health left */
}
