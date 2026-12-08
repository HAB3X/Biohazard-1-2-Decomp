#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"

void f2_func_0066B490(Thing *t);

/* Puts the actor in action 6, substate 0. */
void f2_func_0066B490(Thing *t) {
    t->act[0] = 6;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
