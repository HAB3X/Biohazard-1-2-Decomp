/* BOTH GAMES | game > not sorted yet > hide_actor.c */
/* Hiding an enemy: one function. In File 1 it sits between two of type 58's functions (enemies/type_58/enemy58_f1.c),
   so it is likely type 58's; in File 2 its neighbours are in other files, so it stays here, built for both games. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"

/* Hides the actor and its shadow, clears four of its bytes and takes its health.
   Both games. */
void Enemy_HideAndZeroHealth(Thing *t) {
    t->visible = 0; /* not drawn */
    t->shadow = 0;
    t->params[0] = 0;
    t->params[3] = 0;
    t->params[2] = 0;
    t->params[1] = 0;
    t->hp = 0; /* no health left */
}
