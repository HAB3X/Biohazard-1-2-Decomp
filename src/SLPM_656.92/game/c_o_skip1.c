#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

/* Puts the actor in action 3 and returns 1. */
s32 enter_actor_6edec0_primary_three_and_classify_byte140_candidate(Thing *t) {
    t->act[0] = 3;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
