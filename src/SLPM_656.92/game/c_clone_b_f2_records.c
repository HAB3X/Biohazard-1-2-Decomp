#include "common.h"
#include "thing.h"

extern void (*D_0071A1C8[])(Thing *);
void func_005B78E0(Thing *t);

/* Runs the handler for the actor's current substate when it has a target. */
void func_005B78E0(Thing *t) {
    if (t->target != NULL) {
        D_0071A1C8[t->act[1]](t);
    }
}
