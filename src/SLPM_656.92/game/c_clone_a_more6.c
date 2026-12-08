#include "common.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

extern void (*jtbl_0074FF90[])(Thing *t);
extern void (*jtbl_249FB0)(Thing *t);
extern void (*jtbl_249FB8)(Thing *t);
extern void (*jtbl_24A19C)(Thing *t);
extern void (*jtbl_24A1A0)(Thing *t);
extern void (*jtbl_24A2A0)(Thing *t);
extern void (*jtbl_24A2A8)(Thing *t);
extern void (*jtbl_24A32C)(Thing *t);
extern void (*jtbl_24A338)(Thing *t);
extern void (*jtbl_24A410)(Thing *t);
extern void (*jtbl_24A570)(Thing *t);
void func_006FF230(Thing *t);
void func_00698920(Thing *t);
void func_00698D50(Thing *t);
void func_006B2F30(Thing *t);
void func_006B3010(Thing *t);
void func_006CECE0(Thing *t);
void func_006D2F00(Thing *t);
void func_006D6AD0(Thing *t);
void func_006DA2B0(Thing *t);
void func_006F6BE0(Thing *t);
void func_006FE170(Thing *t);

/* Runs the handler for the actor's current substate. */
void func_006FF230(Thing *t) {
    jtbl_0074FF90[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00698920(Thing *t) {
    (&jtbl_249FB0)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_00698D50(Thing *t) {
    (&jtbl_249FB8)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006B2F30(Thing *t) {
    (&jtbl_24A19C)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006B3010(Thing *t) {
    (&jtbl_24A1A0)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006CECE0(Thing *t) {
    (&jtbl_24A2A0)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006D2F00(Thing *t) {
    (&jtbl_24A2A8)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006D6AD0(Thing *t) {
    (&jtbl_24A32C)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006DA2B0(Thing *t) {
    (&jtbl_24A338)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006F6BE0(Thing *t) {
    (&jtbl_24A410)[t->act[1]](t);
}

/* Runs the handler for the actor's current substate. */
void func_006FE170(Thing *t) {
    (&jtbl_24A570)[t->act[1]](t);
}
