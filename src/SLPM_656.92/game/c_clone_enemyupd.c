#include "common.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"

extern void (*D_0073CC90[])(Thing *t);
void func_006A97D0(Thing *t);

/* Runs the handler for the actor's current substate and marks it with flag 0x100. */
void func_006A97D0(Thing *t) {
    D_0073CC90[t->act[1]](t);
    t->unkC94 |= 0x100;
}
