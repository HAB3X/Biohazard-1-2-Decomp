#include "common.h"
#include "ver.h"
#include "thing.h"

extern void (*jtbl_249DA8[2])(Thing *t);
extern void (*jtbl_249DC0[2])(Thing *t);
void func_006783D0(Thing *t);
void func_00679160(Thing *t);

/* Runs the handler for the actor's current phase. */
void func_006783D0(Thing *t) {
    jtbl_249DA8[t->act[2]](t);
}

/* Runs the handler for the actor's current phase. */
void func_00679160(Thing *t) {
    jtbl_249DC0[t->act[2]](t);
}
